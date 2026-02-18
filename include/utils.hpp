#pragma once

#include <vector>
#include <iostream>
#include "Icomponent.hpp"

namespace Utils {
    std::vector<std::string> split(const std::string &str, const char c);
    inline void displayTristate(TriState value, size_t pin)
    { 
        if (value == TriState::FALSE) Log::Logger::error("pin:" + std::to_string(pin) + "=False");
        if (value == TriState::TRUE) Log::Logger::debug("pin:" + std::to_string(pin) + "=True");
        if (value == TriState::UNDEFINED) Log::Logger::warning("pin:" + std::to_string(pin) + "=Undefined");
    }
};