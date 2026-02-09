#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class True final : public nts::AComponent {
    public:
        True();
        ~True() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
