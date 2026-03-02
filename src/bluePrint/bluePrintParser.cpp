#include "FactoryComponent.hpp"
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <type_traits>

#include "utils.hpp"
#include "FactoryBluePrint.hpp"


bool fileExists(const std::string& path) {
    return std::filesystem::exists(path) && std::filesystem::is_regular_file(path);
}

std::string BluePrintParser::cleanLine(const std::string &line)
{
    std::string newLine = line.substr(0, line.find('#'));
    const std::string whitespace = " \t\r\n";

    size_t first = newLine.find_first_not_of(whitespace);
    if (first == std::string::npos)
        return "";

    size_t last = newLine.find_last_not_of(whitespace);
    return newLine.substr(first, (last - first + 1));
}


bool BluePrintParser::checkState(const std::string& line)
{
    if (line == ".chipsets:"){
        this->actualState = ParserState::CHIPSETS;
        this->chipsetFind = true;
        return true;
    }
    else if (line == ".links:"){
        if (this->chipsetUse == false)
            throw std::runtime_error("Parsing error: .chipsets: never use : ");
        this->actualState = ParserState::LINKS;
        return true;
    }
    else if (line == ".pins:"){
        this->actualState = ParserState::PINS;
        return true;
    }
    return false;
}

void BluePrintParser::parseNone(__attribute_maybe_unused__ const std::string& line,__attribute_maybe_unused__ BluePrint& bp)
{
    Log::Logger::warning("Text find before the chipset");
}

void BluePrintParser::parseChipset(const std::string& line, BluePrint& bp)
{
    if (line.empty())
        return;
    std::istringstream iss(line);
    std::string type;
    std::string name;

    if (iss >> type >> name) {
            if (iss.peek() != EOF)
                throw std::runtime_error("Parsing error: garbage line:");
        if (bp.subComponents.find(name) != bp.subComponents.end())
            throw std::runtime_error("Parsing error: component name already declared in chipset: " + name);
        bp.subComponents[name] = type;
        std::cout << "Chipset set to true: " << type << std::endl;
        this->chipsetUse = true;
        return;
    }
    throw std::runtime_error("Parsing error: garbage line:");
}

void BluePrintParser::parseLink(const std::string& line, BluePrint& bp)
{
    if (line.empty())
        return;
    std::istringstream iss(line);
    std::string strFrom;
    std::string strTo;

    auto getPinRef = [](const std::string& str, std::map<std::string, std::string>& subComponents) -> PinRef {
        size_t sep = str.find(':');
        if (sep == std::string::npos)
            throw std::invalid_argument("Parsing error miss ':' :" + str);
        PinRef ref;
        if (!Utils::is_integer(str.substr(sep + 1)))
            throw std::runtime_error("Parsing error: pin must be an unsigned integer: " + ref.componentName);
        ref.componentName = str.substr(0, sep);
        ref.pin = std::stoul(str.substr(sep + 1));
        if (ref.componentName != "self" && subComponents.find(ref.componentName) == subComponents.end())
            throw std::runtime_error("Parsing error: component name not declared in chipset link: " + ref.componentName);
        return ref;
    };

    if (iss >> strFrom >> strTo) {
        Connection connect;
        if (iss.peek() != EOF)
            throw std::runtime_error("Parsing error: garbage line:");
        try {
            connect.from = getPinRef(strFrom, bp.subComponents);
            connect.to = getPinRef(strTo, bp.subComponents);
            
            bp.PinLink.push_back(connect);
            Log::Logger::debug("Link add: " + strFrom + " -> " + strTo);
        }
        catch (const std::exception& e) {
            throw std::runtime_error("Parsing error link: " + line + ": " + e.what());
        }
    } else {
        throw std::runtime_error("Error parsing line: " + line);
    }
}

void BluePrintParser::parseVisiblePin(const std::string& line, BluePrint& bp)
{
    if (line.empty())
        return;

    std::istringstream iss(line);
    std::string token;
    std::string direction; 

    if (iss >> token >> direction) {
        size_t sep = token.find(':');
        if (sep == std::string::npos)
            throw std::runtime_error("BluePrint Parser: Invalid format");

        std::string internalName = token.substr(0, sep);
        size_t internalPin = std::stoul(token.substr(sep + 1));
        PinState state;
        if (direction == "IN")
            state = PinState::IN;
        else 
            if (direction == "OUT")
                state = PinState::OUT;
            else 
                throw std::runtime_error("BluePrint Parser: Invalid Pin State");

        size_t circuitPinId = bp.ExposePin.size() + 1;
        bp.ExposePin.push_back(std::make_pair(circuitPinId, state));
        Connection link;

        if (state == PinState::IN) {
            link.from.componentName = "self";
            link.from.pin = circuitPinId;
            link.to.componentName = internalName;
            link.to.pin = internalPin;
        } else {
            link.from.componentName = internalName;
            link.from.pin = internalPin;
            link.to.componentName = "self";
            link.to.pin = circuitPinId;
        }

        bp.PinLink.push_back(link);
        Log::Logger::debug("Exposed Pin added: " + std::to_string(circuitPinId) + " (" + direction + ") linked with " + token);
    } 
    else
        throw std::runtime_error("BluePrint Parser: Invalid syntax for .pins: " + line);
}

void BluePrintParser::parseFile(const std::string &path, BluePrintRegistry &bluePrintRegistry)
{
    int countLine(0);

    if (!path.ends_with(".nts"))
        throw std::runtime_error("Blue Print Parser: extension don't match with .nts :" + path);
    if (!fileExists(path))
        throw std::runtime_error("Blue Print Parser: File didn't exist :" + path);
    
    std::ifstream file(path);
    if (!file.is_open()) 
        throw std::runtime_error("Blue Print Parser: Could not open file :" + path);
    
    BluePrint bluePrint;
    bluePrint.type = std::filesystem::path(path).stem().string();
    Log::Logger::debug("Add type:" + bluePrint.type);

    std::string line;
    actualState = ParserState::NONE;


    while (std::getline(file, line)) {
        line = this->cleanLine(line);

        if (this->checkState(line)){
            Log::Logger::debug("Change state:" + line);
            continue;
        }
        try {
            if (line.empty())
                continue;
            if (this->ParsingByState.count(this->actualState))
                this->ParsingByState[this->actualState](line, bluePrint);
        }
        catch (const std::exception &e) {
            throw std::runtime_error(path + ":" + std::to_string(countLine) + ": " + e.what());
        }
    }
    if (this->chipsetFind == false)
        throw std::runtime_error("BluePrint Parser: Invalid syntax no .chipsets");
    Log::Logger::info("Load blue print of type: " + bluePrint.type);
    bluePrintRegistry.addBlueprint(bluePrint.type, bluePrint);
}