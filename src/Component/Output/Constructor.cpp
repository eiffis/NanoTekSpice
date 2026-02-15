#include "Output.hpp"


Output::Output(std::string nameComponent) : nts::AEditable(nameComponent)
{
    this->pinTab.push_back(nts::pin_t{
        .pinState = PinState::OUT, .value = TriState::UNDEFINED});
}
