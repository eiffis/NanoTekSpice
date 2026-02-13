#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class False final : public nts::AEditable {
    public:
        False(std::string nameComponent);
        ~False() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
