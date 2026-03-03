#include "FactoryComponent.hpp"
#include "Circuit.hpp"
#include <map>


std::vector<std::unique_ptr<nts::IComponent>> ComponentF::FactoryCircuit::CreateSubComponent(std::map<std::string, std::string> SubComponentsName)
{
    std::vector<std::unique_ptr<nts::IComponent>> SubComponent;

    try
    {
    Log::Logger::SetLogLvl(Log::Logger::NONE);
    ComponentF::FactoryComponent factoryComp;
    Log::Logger::SetLogLvl(Log::Logger::NONE);

    for (std::pair<std::string, std::string> SubComponentName : SubComponentsName)
        SubComponent.push_back(factoryComp.GetComponent(SubComponentName.first, SubComponentName.second));
    }
    catch(const std::exception& e)
    {
        std::cerr << "Factory:" << e.what() << '\n';
    }
    return SubComponent;
}

std::unique_ptr<nts::IComponent> ComponentF::FactoryCircuit::createCircuitFromeBluePrint(std::string& type, const std::string& name)
{
    if (this->bluePrintRegistry.validBluePrint(type) == false)
        throw std::invalid_argument("No matching blue print:" + type);
    
    const BluePrint &bluePrint = this->bluePrintRegistry.getBlueprint(type);
    Log::Logger::info("create circuit from: " + type);
    return std::make_unique<nts::Circuit>(name, bluePrint, type);
}

nts::Circuit::Circuit(const std::string &name, const BluePrint &bp, std::string &type) :
    AComponent(name)
{
    this->type = type;

    this->_innerSelf.reset(this);

    std::map<std::string, size_t> nameToIndex;

    try
    {
    Log::Logger::SetLogLvl(Log::Logger::NONE);
    ComponentF::FactoryComponent factory;
    Log::Logger::SetLogLvl(Log::Logger::NONE);

    for (auto const& [compName, compType] : bp.subComponents) {
        std::unique_ptr<nts::IComponent> newComp = factory.GetComponent(compType, compName);
        nameToIndex[compName] = this->subComponents.size();
        this->subComponents.push_back(std::move(newComp));
    }
    size_t maxPin = 0;

    for (const auto &pinPair : bp.ExposePin)
        if (pinPair.first > maxPin)
            maxPin = pinPair.first;

    while (this->pinTab.size() < maxPin)
        this->pinTab.push_back(nts::pin_t{PinState::IN, TriState::UNDEFINED, {std::nullopt, 0}});

    for (const auto &pinPair : bp.ExposePin) {
        size_t index = GETPIN(pinPair.first);
        if (index < this->pinTab.size())
            this->pinTab[index].pinState = pinPair.second;
    }
    for (const auto &link : bp.PinLink) {
        if (link.from.componentName == "self") {
            if (nameToIndex.find(link.to.componentName) != nameToIndex.end()) {
                size_t idx = nameToIndex[link.to.componentName];
                this->subComponents[idx]->setLink(
                    link.to.pin, 
                    this->_innerSelf,
                    link.from.pin
                );
            }
            continue;
        }
        if (link.to.componentName == "self") {
             if (nameToIndex.find(link.from.componentName) != nameToIndex.end()) {
                size_t idx = nameToIndex[link.from.componentName];
                this->_internConnection[link.to.pin] = {
                    this->subComponents[idx].get(), 
                    link.from.pin
                };
            }
            continue;
        }
        if (nameToIndex.find(link.from.componentName) != nameToIndex.end() && 
            nameToIndex.find(link.to.componentName) != nameToIndex.end()) {
            
            size_t idxFrom = nameToIndex[link.from.componentName];
            size_t idxTo = nameToIndex[link.to.componentName];

            this->subComponents[idxFrom]->setLink(
                link.from.pin, 
                this->subComponents[idxTo], 
                link.to.pin
            );
            this->subComponents[idxTo]->setLink(
                link.to.pin,
                this->subComponents[idxFrom],
                link.from.pin
            );
        }
    }
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        this->_innerSelf.release();
        throw std::runtime_error("Error");
    }
}

nts::Circuit::~Circuit()
{
    this->_innerSelf.release();
}

void nts::Circuit::simulate(size_t tick)
{
    if (tick == this->_lastTick)
        return;
    this->_lastTick = tick;

    for (auto &component : this->subComponents) {
        component->simulate(tick);
    }

    for (auto &comp : this->subComponents) {
        if (comp->getType() == "output") {
            comp->compute(1); 
        }
    }
}

TriState nts::Circuit::compute(size_t pin)
{
    if (GETPIN(pin) >= this->pinTab.size())
        return TriState::UNDEFINED;

    PinState state = this->pinTab[GETPIN(pin)].pinState;

    if (state == PinState::IN) {
        return this->getLinkedValue(pin);
    }
    if (INFINITE_LOOP(this->count)){
        Log::Logger::debug("Find infinite loop");
        return TriState::UNDEFINED;
    }
    this->count++;
    
    TriState val = TriState::UNDEFINED;

    if (state == PinState::OUT) {
        auto it = _internConnection.find(pin);
        if (it != _internConnection.end()) {
            val = it->second.first->compute(it->second.second);
            this->pinTab[GETPIN(pin)].value = val; 
            this->_isComputing = false;
            return val;
        }
    }
    else if (state == PinState::IN) 
        val = this->getLinkedValue(pin);

    this->count--;
    Log::Logger::warning("UNDEFINED Pin");
    return val;
}