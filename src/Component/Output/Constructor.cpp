#include "Output.hpp"


Output::Output(std::string nameComponent) :  AComponent(nameComponent)
{
    this->type = "output";
    this->pinTab.push_back(nts::pin_t{
        .pinState = PinState::OUT, .value = TriState::UNDEFINED});
}
