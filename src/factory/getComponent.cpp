#include "FactoryComponent.hpp"
#include "Input.hpp"
#include "Output.hpp"
#include "Clock.hpp"
#include "True.hpp"
#include "False.hpp"
#include "Gate.hpp"

#include <map>
#include <functional>

ComponentF::FactoryComponent::FactoryComponent()
    :   ACFactory(*this)
{
    CompRegistry["input"] = []() {
        return std::make_unique<Input>();
    };
    CompRegistry["output"] = []() {
        return std::make_unique<Output>();
    };
    CompRegistry["clock"] = []() {
        return std::make_unique<Clock>();
    };
    CompRegistry["true"] = []() {
        return std::make_unique<True>();
    };
    CompRegistry["false"] = []() {
        return std::make_unique<False>();
    };
    CompRegistry["nor"] = []() {
        return std::make_unique<Gate::Nor>();
    };
}

std::unique_ptr<nts::AComponent> ComponentF::FactoryComponent::GetComponent(std::string type, std::string name)
{
    auto Comp = CompRegistry.find(type);

    if (Comp != CompRegistry.end()){
        Log::Logger::debug("Type: " + type + ": load sucess");
        return Comp->second();
    }
    auto component = this->ACFactory.create(type, name);
    if (component != nullptr){
        Log::Logger::debug("Type: " + type + ": load sucess");
        return component;
    }
    Log::Logger::error("Type: " + type + ": load failed");
    return nullptr;
}