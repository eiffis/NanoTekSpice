#include "True.hpp"

TriState True::compute(size_t pin) 
{
    if (pin > this->pinTab.size())
        throw(nts::Error("True compute"));
    return this->pinTab[GETPIN(pin)].value;
}
