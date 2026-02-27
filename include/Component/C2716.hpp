#pragma once

#include <vector>
#include <string>
#include "nano.hpp"
namespace nts 
{
    class C2716 final : public nts::AComponent
    {
        public:
            C2716(const std::string &nameComponent);
            ~C2716() override = default;
            TriState compute(size_t pin) override;
            void simulate(size_t tick) override;
        private:
            std::vector<char> _memory;
    };
}