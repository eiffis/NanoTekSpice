#include "Input.hpp"

void Input::simulate(size_t tick)
{
    this->_lastTick = tick;
    this->pinTab[0].value = nextInput; 
}
