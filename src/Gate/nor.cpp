#include "Gate.hpp"

Gate::Nor::Nor()
{
    this->type = "Nor";
    this->pinTab.reserve(3);
    this->pinTab.push_back(nts::pin_t{PinState::IN});
    this->pinTab.push_back(nts::pin_t{PinState::IN});
    this->pinTab.push_back(nts::pin_t{PinState::OUT, {1, 2} , TriState::UNDEFINED});
}
TriState Gate::Nor::GetNor(TriState input1, TriState input2) {
    if (input1 == TriState::FALSE && input2 == TriState::FALSE)
        return TriState::TRUE;
    if (input1 == TriState::UNDEFINED || input2 == TriState::UNDEFINED)
        return TriState::UNDEFINED;
    return TriState::FALSE;
}

void Gate::Nor::simulate([[maybe_unused]]size_t tick)
{
    for (nts::pin_t &pin : this->pinTab){
        if (pin.pinState == PinState::OUT){
            pin.value = this->GetNor(this->pinTab[GETPIN(pin.pinIn[0])].value, this->pinTab[GETPIN(pin.pinIn[1])].value);
        }
    }
}

TriState Gate::Nor::compute(size_t pin)
{
    if (this->pinTab[GETPIN(pin)].pinState == PinState::IN)
        throw std::invalid_argument("Pin in can't be compute");
    return this->pinTab[pin].value;
}