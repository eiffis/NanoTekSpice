#include "Circuit.hpp"
#include <filesystem>

nts::Nano::Nano(const std::string &path) :
    tick(0)
{
        BluePrintParser bpParser;
        BluePrintRegistry bpRegistry;

        bpParser.parseFile(path, bpRegistry);
        std::string pathType = std::filesystem::path(path).stem().string();
        const BluePrint &bp = bpRegistry.getBlueprint(pathType);
        std::string name = "name";
        std::string type = "type";
        this->TheComponent = std::make_unique<Circuit>(name, bp, type);
}