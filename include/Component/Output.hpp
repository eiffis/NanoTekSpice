#pragma once

#include <vector>
#include <string>
#include "nano.hpp"


class Output final : public nts::AComponent {
    public :
        Output(std::string nameComponent);
        ~Output() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
    private :
        int count = 0;
};
