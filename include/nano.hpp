#pragma once

#include <vector>
#include <string>
#include <memory>
#include <map>
#include <functional>
#include "logger.hpp"

#define GETPIN(x) (x - 1)

enum class TriState{
    TRUE = 1,
    FALSE = 0,
    UNDEFINED = -1
};

enum class PinState{
    IN,
    OUT
};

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
        private:
            std::unique_ptr<IComponent> TheComponent;
            size_t tick;
    };
}