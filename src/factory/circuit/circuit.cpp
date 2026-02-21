#include "FactoryBluePrint.hpp"
#include "FactoryComponent.hpp"


void ComponentF::FactoryCircuit::loadFromFile(std::string path)
{
    this->bluePrintParser.parseFile(path, this->bluePrintRegistry);
}
