#include "Input.hpp"

Input::Input(std::string nameComponent) : nts::AEditable(nameComponent)
{
    this->type = "input";
    this->pinTab.push_back(nts::pin_t{.pinState = PinState::IN, 
        .value = TriState::UNDEFINED});
}
