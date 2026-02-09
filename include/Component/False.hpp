#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class False final : public nts::AComponent {
    public:
        False();
        ~False() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
