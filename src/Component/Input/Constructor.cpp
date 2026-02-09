#include "Input.hpp"

Input::Input()
{
    this->pinTab.push_back(nts::pin_t{.pinState = PinState::IN, 
        .value = TriState::UNDEFINED});
}