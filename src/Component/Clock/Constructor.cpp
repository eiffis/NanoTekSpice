#include "Clock.hpp"


Clock::Clock(const std::string &nameComponent) : nts::AEditable(nameComponent)
{
    this->type = "clock";
    this->pinTab.push_back(
        nts::pin_t{.pinState = PinState::IN, .value = TriState::UNDEFINED,});
}
