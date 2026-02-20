#include "Clock.hpp"
#include "utils.hpp"

TriState Clock::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(std::exception());
    //Log::Logger::debug("Clock:");
    //Utils::displayTristate(this->pinTab[GETPIN(pin)].value, 0);
    return this->pinTab[GETPIN(pin)].value;
}
