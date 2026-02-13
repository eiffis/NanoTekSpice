#include "FactoryComponent.hpp"
#include <map>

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