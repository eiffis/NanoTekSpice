#include "C2716.hpp"
#include "logger.hpp"
#include <fstream>

namespace nts {
    C2716::C2716(const std::string &nameComponent) : AComponent(nameComponent)
    {
        this->type = "C2716";

        for (int i = 0; i < 24; i++) {
            this->pinTab.push_back(nts::pin_t{PinState::IN, TriState::UNDEFINED, {std::nullopt, 0}});
        }

        this->pinTab[GETPIN(9)].pinState = PinState::OUT;
        this->pinTab[GETPIN(10)].pinState = PinState::OUT;
        this->pinTab[GETPIN(11)].pinState = PinState::OUT;

        this->pinTab[GETPIN(13)].pinState = PinState::OUT;
        this->pinTab[GETPIN(14)].pinState = PinState::OUT;
        this->pinTab[GETPIN(15)].pinState = PinState::OUT;
        this->pinTab[GETPIN(16)].pinState = PinState::OUT;
        this->pinTab[GETPIN(17)].pinState = PinState::OUT;

        std::ifstream file("rom.bin", std::ios::binary);
        this->_memory.resize(2048, 0);

        if (file.is_open()) {
            file.read(this->_memory.data(), 2048);
            file.close();
        } else 
           Log::Logger::warning("Warning:can't open rom.bin");
    }

    void C2716::simulate(size_t tick)
    {
        if (tick == this->_lastTick)
            return;
        this->_lastTick = tick;
    }

    TriState C2716::compute(size_t pin)
    {
        int bitToExtract = -1;
        if (pin == 9)       bitToExtract = 0;
        else if (pin == 10) bitToExtract = 1;
        else if (pin == 11) bitToExtract = 2;
        else if (pin == 13) bitToExtract = 3;
        else if (pin == 14) bitToExtract = 4;
        else if (pin == 15) bitToExtract = 5;
        else if (pin == 16) bitToExtract = 6;
        else if (pin == 17) bitToExtract = 7;

        if (bitToExtract == -1)
            return TriState::UNDEFINED;

        if (this->getLinkedValue(18) != TriState::FALSE || 
            this->getLinkedValue(20) != TriState::FALSE) {
            return TriState::UNDEFINED;
        }

        size_t addressPins[11] = {8, 7, 6, 5, 4, 3, 2, 1, 23, 22, 19};
        size_t address = 0;

        for (int i = 0; i < 11; ++i) {
            TriState val = this->getLinkedValue(addressPins[i]);

            if (val == TriState::UNDEFINED)
                return TriState::UNDEFINED;
            if (val == TriState::TRUE)
                address |= (1 << i);
        }

        if (address >= 2048)
            return TriState::UNDEFINED;

        char data = this->_memory[address];

        if ((data >> bitToExtract) & 1) 
            return TriState::TRUE;
        else
            return TriState::FALSE;

        return TriState::UNDEFINED;
    }
}