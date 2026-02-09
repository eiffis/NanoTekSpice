#include "Clock.hpp"


void Clock::simulate(size_t tick)
{
    if (tick == _lastTick)
        return (void)tick;
    _lastTick = tick;
    if (this->pinTab[0].value == TriState::TRUE)
        this->pinTab[0].value = TriState::FALSE;
    else if (this->pinTab[0].value == TriState::UNDEFINED) 
        this->pinTab[0].value = TriState::TRUE;
    else if (this->pinTab[0].value == TriState::FALSE)
        this->pinTab[0].value = TriState::TRUE;
}
