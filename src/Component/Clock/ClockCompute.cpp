#include "Clock.hpp"


TriState Clock::compute(size_t pin)
{
    if (pin >= this->pinTab.size())
        throw(std::exception());
    return this->pinTab[GETPIN(pin)].value;
}
