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

void Gate::Nor::simulate(size_t tick)
{
    this->_lastTick = tick;

    TriState in1 = this->pinTab[GETPIN(1)].value;
    TriState in2 = this->pinTab[GETPIN(2)].value;
    TriState result = this->GetNor(in1, in2);

    this->pinTab[GETPIN(3)].value = result;
}

TriState Gate::Nor::compute(size_t pin)
{
    if (this->pinTab[GETPIN(pin)].pinState == PinState::IN)
        throw std::invalid_argument("Pin in can't be compute");
    return this->pinTab[pin].value;
}