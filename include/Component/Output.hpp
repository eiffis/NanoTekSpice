#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class Output final : public nts::AComponent {
    public :
        Output();
        ~Output() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
