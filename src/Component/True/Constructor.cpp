#include "True.hpp"

True::True(std::string nameComponent) : nts::AEditable(nameComponent)
{
    this->pinTab.push_back(
        nts::pin_t{.pinState = PinState::IN, .value = TriState::TRUE,});
}
