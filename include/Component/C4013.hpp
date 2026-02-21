#pragma once
#include "Icomponent.hpp"

namespace nts {
    class C4013 : public AComponent {
        public:
            C4013(const std::string &nameComponent);
            ~C4013() = default;

            void simulate(size_t tick) override;
            TriState compute(size_t pin) override;

        private:
            TriState _prevClock1 = TriState::UNDEFINED;
            TriState _q1 = TriState::UNDEFINED;
            TriState _qb1 = TriState::UNDEFINED;

            TriState _prevClock2 = TriState::UNDEFINED;
            TriState _q2 = TriState::UNDEFINED;
            TriState _qb2 = TriState::UNDEFINED;

            void simulateFlipFlop(size_t clockPin, size_t dataPin, size_t setPin, size_t resetPin, 
                                  TriState &prevClock, TriState &q, TriState &qb);
    };
}