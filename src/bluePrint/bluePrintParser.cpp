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

void BluePrintParser::parseNone(const std::string& line, BluePrint& bp)
{
    Log::Logger::warning("Text find before the chipset");
}

void BluePrintParser::parseChipset(const std::string& line, BluePrint& bp)
{

}

void BluePrintParser::parseLink(const std::string& line, BluePrint& bp)
{
}

void BluePrintParser::parseVisiblePin(const std::string& line, BluePrint& bp)
{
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
            std::cout << line << std::endl; 
            if (this->ParsingByState.count(this->actualState))
                this->ParsingByState[this->actualState](line, bluePrint);
        }
        catch (const std::exception &e) {
            throw std::runtime_error(path + ":" + std::to_string(countLine) + ": " + e.what());
        }
    }
    bluePrintRegistry.addBlueprint(bluePrint.type, bluePrint);
}