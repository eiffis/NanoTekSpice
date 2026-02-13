#include "FactoryBluePrint.hpp"
#include "FactoryComponent.hpp"


void ComponentF::FactoryCircuit::loadFromFile(std::string path)
{
    this->bluePrintParser.parseFile(path, this->bluePrintRegistry);
}

//std::unique_ptr<nts::IComponent> ComponentF::FactoryCircuit::GetCircuit(const std::string& type, const std::string& name)
//{
//
//}