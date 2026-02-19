#include "Output.hpp"


TriState Output::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(std::exception());
    this->pinTab[GETPIN(pin)].value = this->getLinkedValue(1);
    return this->pinTab[GETPIN(pin)].value;
}
