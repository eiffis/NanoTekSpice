#pragma once

#include <vector>
#include <string>
#include "nano.hpp"
namespace nts 
{
    class Logger final : public nts::AComponent
    {
        public:
            Logger(const std::string &nameComponent);
            ~Logger() override = default;
            TriState compute(size_t pin) override;
            void simulate(size_t tick) override;
        private:
            TriState _prevClock = TriState::UNDEFINED;
    };
}