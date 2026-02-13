#include "False.hpp"


False::False(std::string nameComponent) : nts::AEditable(nameComponent)
{
    this->pinTab.push_back(
        nts::pin_t{.pinState = PinState::IN, .value = TriState::FALSE});
}
