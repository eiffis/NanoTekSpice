#include "Clock.hpp"


void Clock::simulate(size_t tick)
{
    if (tick == _lastTick)
        return;
    _lastTick = tick;
    
    if (this->nextInput == TriState::UNDEFINED){
        this->pinTab[0].value = TriState::UNDEFINED;
        return;
    }
    if (this->pinTab[0].value == TriState::UNDEFINED){
        this->pinTab[0].value = this->nextInput;
        return;
    }
    this->pinTab[0].value = this->nextInput;
    if (this->pinTab[0].value == TriState::TRUE)
        this->pinTab[0].value = TriState::FALSE;
    else if (this->pinTab[0].value == TriState::FALSE)
        this->pinTab[0].value = TriState::TRUE;
}
