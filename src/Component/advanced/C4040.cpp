#include "C4040.hpp"

namespace nts {
    C4040::C4040(const std::string &nameComponent) : AComponent(nameComponent)
    {
        this->type = "4040";
        this->_counter = 0;
        this->_prevClock = TriState::UNDEFINED;
        
        for (int i = 0; i < 16; i++)
            this->pinTab.push_back(nts::pin_t{PinState::IN, TriState::UNDEFINED, {std::nullopt, 0}});

        this->pinTab[GETPIN(9)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(7)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(5)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(4)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(6)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(13)].pinState = PinState::OUT;
        this->pinTab[GETPIN(12)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(14)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(15)].pinState = PinState::OUT; 
        this->pinTab[GETPIN(1)].pinState = PinState::OUT;
        this->pinTab[GETPIN(2)].pinState = PinState::OUT;
        this->pinTab[GETPIN(3)].pinState = PinState::OUT;
    }

    void C4040::simulate(size_t tick)
    {
        if (tick == this->_lastTick)
            return;
        this->_lastTick = tick;
        TriState clock = this->getLinkedValue(10);
        TriState reset = this->getLinkedValue(11);

        if (reset == TriState::TRUE)
            _counter = 0;
        else if (_prevClock == TriState::TRUE && clock == TriState::FALSE) {
            _counter++;
            if (_counter > 4095)
                _counter = 0;
        }
        _prevClock = clock;
    }

    TriState C4040::compute(size_t pin)
    {
        if (pin == 9)  
            return (_counter & (1 << 0))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 7)  
            return (_counter & (1 << 1))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 5)  
            return (_counter & (1 << 2))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 4)  
            return (_counter & (1 << 3))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 6)  
            return (_counter & (1 << 4))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 13) 
            return (_counter & (1 << 5))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 12) 
            return (_counter & (1 << 6))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 14) 
            return (_counter & (1 << 7))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 15) 
            return (_counter & (1 << 8))  ? TriState::TRUE : TriState::FALSE; 
        if (pin == 1)  
            return (_counter & (1 << 9))  ? TriState::TRUE : TriState::FALSE;
        if (pin == 2)  
            return (_counter & (1 << 10)) ? TriState::TRUE : TriState::FALSE;
        if (pin == 3)  
            return (_counter & (1 << 11)) ? TriState::TRUE : TriState::FALSE;

        return TriState::UNDEFINED;
    }
}