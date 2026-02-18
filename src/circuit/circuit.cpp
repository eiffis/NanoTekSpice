#include "FactoryComponent.hpp"
#include "Circuit.hpp"
#include <map>

ComponentF::FactoryComponent factoryComp;

std::vector<std::unique_ptr<nts::IComponent>> ComponentF::FactoryCircuit::CreateSubComponent(std::map<std::string, std::string> SubComponentsName)
{
    std::vector<std::unique_ptr<nts::IComponent>> SubComponent;

    for (std::pair<std::string, std::string> SubComponentName : SubComponentsName)
        SubComponent.push_back(factoryComp.GetComponent(SubComponentName.first, SubComponentName.second));
    return SubComponent;
}

std::unique_ptr<nts::IComponent> ComponentF::FactoryCircuit::createCircuitFromeBluePrint(std::string& type, const std::string& name)
{
    if (this->bluePrintRegistry.validBluePrint(type) == false)
        throw std::invalid_argument("No matching blue print:" + type);
    
    const BluePrint &bluePrint = this->bluePrintRegistry.getBlueprint(type);
    for (auto bpSelfComp : bluePrint.subComponents){
        std::cout << bpSelfComp.second << std::endl;
    }
    Log::Logger::info("create circuit from: " + type);
    return std::make_unique<nts::Circuit>(name, bluePrint, type);
}

nts::Circuit::Circuit(const std::string &name, const BluePrint &bp, std::string &type) :
    AComponent(name)
{
    this->type = type;
}