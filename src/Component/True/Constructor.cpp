#include "True.hpp"

True::True()
{
    this->pinTab.push_back(
        nts::pin_t{.pinState = PinState::IN, .value = TriState::TRUE,});
}
