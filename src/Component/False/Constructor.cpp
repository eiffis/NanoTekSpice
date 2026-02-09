#include "False.hpp"


False::False()
{
    this->pinTab.push_back(
        nts::pin_t{.pinState = PinState::IN, .value = TriState::FALSE});
}
