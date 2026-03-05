#include "Clock.hpp"
#include "utils.hpp"

TriState Clock::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(nts::Error("Clock compute"));
    //Log::Logger::debug("Clock:");
    //Utils::displayTristate(this->pinTab[GETPIN(pin)].value, 0);
    return this->pinTab[GETPIN(pin)].value;
}
