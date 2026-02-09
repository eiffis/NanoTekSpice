#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class Input final : public nts::AComponent {
    public:
        Input();
        ~Input() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
