#pragma once

#include <map>
#include <functional>

#include "bluePrint.hpp"

class BluePrintRegistry
{
    public:
        BluePrintRegistry() = default;

        bool validBluePrint(const std::string& type) const {
            return BluePrintsMap.find(type) != BluePrintsMap.end();
        }

        void addBlueprint(const std::string& type, const BluePrint& bluePrint) {
            BluePrintsMap[type] = bluePrint;
        }

        const BluePrint& getBlueprint(const std::string& type) const {
            return BluePrintsMap.at(type);
        }
    private:
        std::map<std::string, BluePrint> BluePrintsMap;
};

enum class ParserState {
    NONE,
    CHIPSETS,
    LINKS,
    PINS
};

class BluePrintParser {
    public:
        BluePrintParser()
        : actualState(ParserState::NONE)
        {
            ParsingByState[ParserState::NONE]      = [this](const std::string& line, BluePrint& bluePrint) {   parseNone(line, bluePrint);};
            ParsingByState[ParserState::CHIPSETS]  = [this](const std::string& line, BluePrint& bluePrint) {   parseChipset(line, bluePrint);};
            ParsingByState[ParserState::LINKS]     = [this](const std::string& line, BluePrint& bluePrint) {      parseLink(line, bluePrint);};
            ParsingByState[ParserState::PINS]      = [this](const std::string& line, BluePrint& bluePrint) {parseVisiblePin(line, bluePrint);};
        }

        
        //void parseDirectory(const std::string& path, BluePrintRegistry& registry);
        void parseFile(const std::string& path, BluePrintRegistry& registry);
        std::string cleanLine(const std::string &line);

    private:
        bool chipsetFind = false;
        bool chipsetUse = false;
        ParserState actualState;
        std::map<ParserState, std::function<void(const std::string&, BluePrint&)>> ParsingByState;

        bool checkState(const std::string &line);

        void parseNone(__attribute_maybe_unused__ const std::string& line, __attribute_maybe_unused__ BluePrint& bp);
        void parseChipset(const std::string& line, BluePrint& bp);
        void parseLink(const std::string& line, BluePrint& bp);
        void parseVisiblePin(const std::string& line, BluePrint& bp);
};
