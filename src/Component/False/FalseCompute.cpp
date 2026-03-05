#include "False.hpp"


TriState False::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(nts::Error("FALSE compute"));
    return this->pinTab[GETPIN(pin)].value;
}
