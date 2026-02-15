#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class Clock final : public nts::AEditable
{
    public:
        Clock(const std::string &nameComponent);
        ~Clock() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
