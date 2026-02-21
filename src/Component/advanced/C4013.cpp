#include "C4013.hpp"

namespace nts {
    C4013::C4013(const std::string &nameComponent) : AComponent(nameComponent)
    {
        this->type = "4013";
        
        for (int i = 0; i < 14; i++)
            this->pinTab.push_back(nts::pin_t{PinState::IN, TriState::UNDEFINED, {std::nullopt, 0}});

        this->pinTab[GETPIN(1)].pinState = PinState::OUT;
        this->pinTab[GETPIN(2)].pinState = PinState::OUT;
        this->pinTab[GETPIN(13)].pinState = PinState::OUT;
        this->pinTab[GETPIN(12)].pinState = PinState::OUT;
    }

    void C4013::simulateFlipFlop(size_t clockPin, size_t dataPin, size_t setPin, size_t resetPin, 
                            TriState &prevClock, TriState &q, TriState &qb) 
    {
        TriState clock = this->getLinkedValue(clockPin);
        TriState data = this->getLinkedValue(dataPin);
        TriState set = this->getLinkedValue(setPin);
        TriState reset = this->getLinkedValue(resetPin);

        if (set == TriState::TRUE && reset == TriState::FALSE) {
            q = TriState::TRUE;
            qb = TriState::FALSE;
        } 
        else if (set == TriState::FALSE && reset == TriState::TRUE) {
            q = TriState::FALSE;
            qb = TriState::TRUE;
        } 
        else if (set == TriState::TRUE && reset == TriState::TRUE) {
            q = TriState::TRUE;
            qb = TriState::TRUE;
        }
        else if (prevClock == TriState::FALSE && clock == TriState::TRUE) {
            if (data != TriState::UNDEFINED) {
                q = data;
                qb = (data == TriState::TRUE) ? TriState::FALSE : TriState::TRUE;
            } else {
                q = TriState::UNDEFINED;
                qb = TriState::UNDEFINED;
            }
        }
        prevClock = clock;
    }

    void C4013::simulate(size_t tick)
    {
        if (tick == this->_lastTick)
            return;
        this->_lastTick = tick;

        simulateFlipFlop(3, 5, 6, 4, _prevClock1, _q1, _qb1);
        simulateFlipFlop(11, 9, 8, 10, _prevClock2, _q2, _qb2);
    }

    TriState C4013::compute(size_t pin)
    {

        if (pin == 1)
            return _q1;
        if (pin == 2)
            return _qb1;
        if (pin == 13)
            return _q2;
        if (pin == 12)
            return _qb2;
        return TriState::UNDEFINED;
    }
}