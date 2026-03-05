#include "C4514.hpp"

namespace nts {
    C4514::C4514(const std::string &nameComponent) : AComponent(nameComponent)
    {
        this->type = "4514";
        
        for (int i = 0; i < 24; i++)
            this->pinTab.push_back(nts::pin_t{PinState::IN, TriState::UNDEFINED, {std::nullopt, 0}});

        const size_t outPins[16] = {11, 9, 10, 8, 7, 6, 5, 4, 18, 17, 20, 19, 14, 13, 16, 15};
        for (size_t pin : outPins) {
            this->pinTab[GETPIN(pin)].pinState = PinState::OUT;
        }
    }

    void C4514::simulate(size_t tick)
    {
        if (tick == this->_lastTick)
            return;
        this->_lastTick = tick;
    }

    TriState C4514::compute(size_t pin)
    {
        const size_t outPins[16] = {11, 9, 10, 8, 7, 6, 5, 4, 18, 17, 20, 19, 14, 13, 16, 15};
        bool isOutPin = false;

        for (size_t p : outPins) {
            if (p == pin) {
                isOutPin = true;
                break;
            }
        }
        if (!isOutPin) return TriState::UNDEFINED;
        TriState inhibit = this->getLinkedValue(23);
        if (inhibit == TriState::TRUE)
            return TriState::FALSE;
        TriState strobe = this->getLinkedValue(1);
        if (strobe == TriState::TRUE) {
            _latchA = this->getLinkedValue(2);
            _latchB = this->getLinkedValue(3);
            _latchC = this->getLinkedValue(21);
            _latchD = this->getLinkedValue(22);
        } else if (strobe == TriState::UNDEFINED) {
            _latchA = TriState::UNDEFINED;
            _latchB = TriState::UNDEFINED;
            _latchC = TriState::UNDEFINED;
            _latchD = TriState::UNDEFINED;
        }
        if (inhibit == TriState::UNDEFINED || 
            _latchA == TriState::UNDEFINED || 
            _latchB == TriState::UNDEFINED || 
            _latchC == TriState::UNDEFINED || 
            _latchD == TriState::UNDEFINED) {
            return TriState::UNDEFINED;
        }
        int val = 0;
        if (_latchA == TriState::TRUE) val += 1;
        if (_latchB == TriState::TRUE) val += 2;
        if (_latchC == TriState::TRUE) val += 4;
        if (_latchD == TriState::TRUE) val += 8;
        if (pin == outPins[val])
            return TriState::TRUE;   
        return TriState::FALSE;
    }
}
