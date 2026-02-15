#pragma once

#include <vector>
#include <string>
#include "nano.hpp"

class True final : public nts::AEditable {
    public:
        True(std::string nameComponent);
        ~True() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};
