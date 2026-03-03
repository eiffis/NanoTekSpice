#include "FactoryComponent.hpp"
#include "Input.hpp"
#include "Output.hpp"
#include "Clock.hpp"
#include "True.hpp"
#include "False.hpp"
#include "Gate.hpp"
#include "C4013.hpp"
#include "C2716.hpp"
#include "C4040.hpp"
#include "Logger.hpp"

#include <map>
#include <functional>

ComponentF::FactoryComponent::FactoryComponent()
{
    CompRegistry["input"] = [](const std::string &name) {
        return std::make_unique<Input>(name);
    };
    CompRegistry["output"] = [](const std::string &name) {
        return std::make_unique<Output>(name);
    };
    CompRegistry["clock"] = [](const std::string &name) {
        return std::make_unique<Clock>(name);
    };
    CompRegistry["true"] = [](const std::string &name) {
        return std::make_unique<True>(name);
    };
    CompRegistry["false"] = [](const std::string &name) {
        return std::make_unique<False>(name);
    };
    CompRegistry["nor"] = [](const std::string &name) {
        return std::make_unique<Gate::Nor>(name);
    };
    CompRegistry["4013"] = [](const std::string &name) {
        return std::make_unique<nts::C4013>(name);
    };
    CompRegistry["logger"] = [](const std::string &name) {
        return std::make_unique<nts::Logger>(name);
    };
    CompRegistry["2716"] = [](const std::string &name) {
        return std::make_unique<nts::C2716>(name);
    };
    CompRegistry["4040"] = [](const std::string &name) {
        return std::make_unique<nts::C4040>(name);
    };
}

std::unique_ptr<nts::IComponent> ComponentF::FactoryComponent::GetComponent(std::string type,const std::string& name)
{
    auto Comp = CompRegistry.find(type);

    if (Comp != CompRegistry.end()){
        Log::Logger::debug("Type: " + type + ": load sucess");
        return Comp->second(name);
    }
    try
    {
        Log::Logger::SetLogLvl(Log::Logger::NONE);
        ComponentF::FactoryCircuit FactoryC;
        
        std::unique_ptr<nts::IComponent> newComponent = FactoryC.createCircuitFromeBluePrint(type, name);
        Log::Logger::SetLogLvl(Log::Logger::DEBUG);
        Log::Logger::debug("Type: " + type + ": load sucess");
        return newComponent;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        throw std::runtime_error("Invalid type: " + type);
    }
    throw std::runtime_error("Invalid type: " + type);
}