#pragma once
#include "Icomponent.hpp"


namespace nts {
    class C4040 : public AComponent {
        public:
            C4040(const std::string &nameComponent);
            ~C4040() override = default;

            void simulate(size_t tick) override;
            TriState compute(size_t pin) override;
        private:
            std::size_t _counter;
            TriState _prevClock;
            std::map<std::size_t, std::size_t> _pinToBit;
    };
}