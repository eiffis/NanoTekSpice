#pragma once

#include <vector>
#include <string>
#include <memory>
#include <map>
#include <functional>
#include "logger.hpp"
#include "Icomponent.hpp"

#define GETPIN(x) (x - 1)

namespace nts {

    class IComponent;

    class Nano
    {
        public:
            Nano() = default; 
            IComponent &getComponent() const {
                return *TheComponent;
            }
            size_t getTick() const {
                return tick;
            }
            void incrementTick() {
                tick += 1;
            }
        private:
            std::unique_ptr<IComponent> TheComponent;
            size_t tick;
    };
}