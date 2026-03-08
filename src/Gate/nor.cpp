#include "Gate.hpp"
#include "Icomponent.hpp"

Gate::Nor::Nor(const std::string &nameComponent) : nts::AComponent(nameComponent)
{
    this->type = "Nor";
    this->pinTab.reserve(3);
    this->pinTab.push_back(nts::pin_t{
        PinState::IN,
        TriState::UNDEFINED,
        {std::nullopt, 0}
    });
    this->pinTab.push_back(nts::pin_t{
        PinState::IN,
        TriState::UNDEFINED,
        {std::nullopt, 0}
    });
    this->pinTab.push_back(nts::pin_t{
        PinState::OUT,
        TriState::UNDEFINED,
        {std::nullopt, 0}
    });
}

#include "utils.hpp"

void Gate::Nor::simulate(size_t tick)
{
    //std::cerr << "Simulate Nor:1" << std::endl;
    this->_lastTick = tick; 
}

TriState Gate::Nor::compute(size_t pin)
{
    //std::cerr << "Compute Nor:1 attemp:" << this->count << std::endl;
    if (INFINITE_LOOP(this->count)){
        Log::Logger::debug("Find infinite loop");
        return TriState::UNDEFINED;
    }
    
    this->count++;
    
    if (pin == 3) {
        TriState in1 = this->getLinkedValue(1);
        if (in1 == TriState::TRUE) {
            this->count--;
            return TriState::FALSE;
        }
        TriState in2 = this->getLinkedValue(2);

        if (in2 == TriState::TRUE) {
            this->count--;
            return TriState::FALSE;
        }

        this->count--;
        if (in1 == TriState::FALSE && in2 == TriState::FALSE)
            return TriState::TRUE;
        return TriState::UNDEFINED;
    }
    
    if (pin == 1 || pin == 2) {
        TriState val = this->getLinkedValue(pin);
        this->count--;
        return val;
    }
        
    this->count--;
    Log::Logger::debug("UNDEFINED NOR");
    return TriState::UNDEFINED;
}