#include "Clock.hpp"


void Clock::simulate(size_t tick)
{
    if (tick == _lastTick)
        return;
    _lastTick = tick; 
    if (this->nextInput == TriState::TRUE)
        this->nextInput = TriState::FALSE;
    else if (this->nextInput == TriState::UNDEFINED) 
        this->nextInput = TriState::TRUE;
    else if (this->nextInput == TriState::FALSE)
        this->nextInput = TriState::TRUE;
}
