#include "FactoryComponent.hpp"
#include <map>

ComponentF::FactoryComponent factoryComp;

std::vector<std::unique_ptr<nts::IComponent>> ComponentF::FactoryCircuit::CreateSubComponent(std::map<std::string, std::string> SubComponentsName)
{
    std::vector<std::unique_ptr<nts::IComponent>> SubComponent;

    for (auto SubComponent : SubComponentsName);
}

std::unique_ptr<nts::IComponent> ComponentF::FactoryCircuit::createCircuitFromeBluePrint(const std::string& type, const std::string& name)
{
    if (this->bluePrintRegistry.validBluePrint(type) == false)
        throw std::invalid_argument("No matching blue print:" + type);
    
    const BluePrint &bluePrint = this->bluePrintRegistry.getBlueprint(type);
    for (auto bpSelfComp : bluePrint.subComponents){
        std::cout << bpSelfComp.second << std::endl;
    }
    Log::Logger::info("create circuit from: " + type);
    return nullptr;
}