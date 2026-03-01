#include "Logger.hpp"
#include <fstream>

namespace nts {
    Logger::Logger(const std::string &nameComponent) : AComponent(nameComponent)
    {
        this->type = "logger";
        
        for (int i = 0; i < 10; i++)
            this->pinTab.push_back(nts::pin_t{PinState::IN, TriState::UNDEFINED, {std::nullopt, 0}});

        std::ofstream file("./log.bin", std::ios::trunc);
        file.close();
    }

    void Logger::simulate(size_t tick)
    {
        if (tick == this->_lastTick)
            return;
        TriState clockVal = this->getLinkedValue(9);
        TriState inhibitVal = this->getLinkedValue(10);

        bool isRisingEdge = (this->_prevClock == TriState::FALSE && clockVal == TriState::TRUE);
        this->_lastTick = tick;
        char c = 0;

        if (!(inhibitVal == TriState::FALSE && isRisingEdge)){
            this->_prevClock = clockVal;
            Log::Logger::debug("Inhibit value is true && !RisingEdge");
            return;
        }

        for (int i = 1; i < 9; ++i){
            Log::Logger::debug("i: " + std::to_string(i));
            TriState bitValue = this->getLinkedValue(i);

            if (bitValue == TriState::UNDEFINED)
                return;
            if (bitValue == TriState::TRUE){
                Log::Logger::debug("bitValue set to true");
                c |= (1 << (i - 1));
            }
        }
        this->_prevClock = clockVal;

        std::ofstream file("./log.bin", std::ios::app);

        if (file.is_open()) {
            file.put(c);
            file.close();
        }
    }

    TriState Logger::compute(__attribute_maybe_unused__ size_t pin)
    {
        return TriState::UNDEFINED;
    }
}