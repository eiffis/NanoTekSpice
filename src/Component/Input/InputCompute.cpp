#include "Input.hpp"


TriState Input::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(nts::Error("Input compute"));
    return this->pinTab[GETPIN(pin)].value;
}
