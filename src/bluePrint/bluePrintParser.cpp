#include "FactoryComponent.hpp"
#include <stdexcept>
#include <filesystem>
#include <fstream>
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
        return true;
    }
    else if (line == ".links:"){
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
        bp.subComponents[name] = type;
    }
}

void BluePrintParser::parseLink(const std::string& line, BluePrint& bp)
{
    if (line.empty())
        return;
    std::istringstream iss(line);
    std::string strFrom;
    std::string strTo;

    auto getPinRef = [](const std::string& str) -> PinRef {
        size_t sep = str.find(':');
        if (sep == std::string::npos)
            throw std::invalid_argument("Parsing error miss ':' :" + str);
        PinRef ref;
        ref.componentName = str.substr(0, sep);
        ref.pin = std::stoul(str.substr(sep + 1));
        return ref;
    };

    if (iss >> strFrom >> strTo) {
        Connection connect;
        
        try {
            connect.from = getPinRef(strFrom);
            connect.to = getPinRef(strTo);
            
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
    Log::Logger::warning("No parser for pin");
}

void BluePrintParser::parseFile(const std::string &path, BluePrintRegistry &bluePrintRegistry)
{
    int countLine(0);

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
            //std::cout << line << std::endl; 
            if (this->ParsingByState.count(this->actualState))
                this->ParsingByState[this->actualState](line, bluePrint);
        }
        catch (const std::exception &e) {
            throw std::runtime_error(path + ":" + std::to_string(countLine) + ": " + e.what());
        }
    }
    Log::Logger::info("Load blue print of type: " + bluePrint.type);
    bluePrintRegistry.addBlueprint(bluePrint.type, bluePrint);
}