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

TriState Gate::Nor::GetNor(TriState input1, TriState input2) {
    if (input1 == TriState::FALSE && input2 == TriState::FALSE)
        return TriState::TRUE;
    if (input1 == TriState::UNDEFINED || input2 == TriState::UNDEFINED)
        return TriState::UNDEFINED;
    return TriState::FALSE;
}

#include "utils.hpp"

void Gate::Nor::simulate(size_t tick)
{
    this->_lastTick = tick; 
}

TriState Gate::Nor::compute(size_t pin)
{
    //Log::Logger::debug("compute nor");
    if (pin == 3) {
        TriState in1 = this->getLinkedValue(1);
        TriState in2 = this->getLinkedValue(2);

        if (in1 == TriState::TRUE || in2 == TriState::TRUE)
            return TriState::FALSE;
        else if (in1 == TriState::FALSE && in2 == TriState::FALSE)
            return TriState::TRUE;
        return TriState::UNDEFINED;
    }
    if (pin == 1 || pin == 2)
        return this->getLinkedValue(pin);
    Log::Logger::debug("UNDEFINED NOR");
    return TriState::UNDEFINED;
}