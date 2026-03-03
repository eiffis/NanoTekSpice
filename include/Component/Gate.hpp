#pragma once

#include "nano.hpp"

namespace Gate {
    class Nor final : public nts::AComponent {
        public:
            Nor(const std::string &nameComponent);
            ~Nor() override = default;
            void simulate(size_t tick) override; 
            TriState compute(size_t pin) override;
            TriState GetNor(TriState input1, TriState input2);
        private:
            int count = 0;
    };
}