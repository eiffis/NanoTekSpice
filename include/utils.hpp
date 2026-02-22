#pragma once

#include <vector>
#include <iostream>
#include <algorithm>
#include <cctype>
#include "Icomponent.hpp"


namespace Utils {
    std::vector<std::string> split(const std::string &str, const char c);
    inline void displayTristate(TriState value, size_t pin)
    { 
        if (value == TriState::FALSE) Log::Logger::error("pin:" + std::to_string(pin) + "=False");
        if (value == TriState::TRUE) Log::Logger::debug("pin:" + std::to_string(pin) + "=True");
        if (value == TriState::UNDEFINED) Log::Logger::warning("pin:" + std::to_string(pin) + "=Undefined");
    }

    inline bool is_integer(const std::string& s) {
        return !s.empty() && std::all_of(s.begin(), s.end(), [](unsigned char c) {
            return std::isdigit(c);
        });
    }
};