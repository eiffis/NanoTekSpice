#include "Output.hpp"


Output::Output()
{
    this->pinTab.push_back(nts::pin_t{
        .pinState = PinState::OUT, .value = TriState::UNDEFINED});
}
