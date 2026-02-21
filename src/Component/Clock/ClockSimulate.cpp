#include "Clock.hpp"


void Clock::simulate(size_t tick)
{
    if (tick == _lastTick)
        return;
    _lastTick = tick;
    
    if (this->nextInput == TriState::UNDEFINED) {
        this->pinTab[0].value = TriState::UNDEFINED;
        return;
    }
    
    this->pinTab[0].value = this->nextInput;
    if (this->pinTab[0].value == TriState::TRUE)
        this->nextInput = TriState::FALSE;
    else if (this->pinTab[0].value == TriState::FALSE)
        this->nextInput = TriState::TRUE;
}
