#include "FactoryComponent.hpp"
#include "Input.hpp"
#include "Output.hpp"
#include "Clock.hpp"
#include "True.hpp"
#include "False.hpp"
#include "Gate.hpp"

#include <map>
#include <functional>

ComponentF::FactoryComponent::FactoryComponent(const std::string &name)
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
}

std::unique_ptr<nts::IComponent> ComponentF::FactoryComponent::GetComponent(std::string type, std::string name)
{
    auto Comp = CompRegistry.find(type);

    if (Comp != CompRegistry.end()){
        Log::Logger::debug("Type: " + type + ": load sucess");
        return Comp->second(name);
    }
    return nullptr;
}