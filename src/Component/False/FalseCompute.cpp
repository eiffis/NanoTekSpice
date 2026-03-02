#include "False.hpp"


TriState False::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(std::runtime_error("FALSE compute"));
    return this->pinTab[GETPIN(pin)].value;
}
