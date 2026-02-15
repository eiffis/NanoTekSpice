#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class Input final : public nts::AEditable
{
    public:
        Input(std::string nameComponent);
        ~Input() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
