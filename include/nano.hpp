#pragma once

#include <vector>
#include <string>
#include <memory>
#include <map>
#include <functional>
#include "logger.hpp"
#include "FactoryComponent.hpp"
#include "Icomponent.hpp"
#include "AEditable.hpp"

#define INFINITE_LOOP(x) (x > 10000)

namespace nts {

    class Nano
    {
        public:
            Nano(){}
            Nano(const std::string &fileName); 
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

            ComponentF::FactoryCircuit FCircuit;
            ComponentF::FactoryComponent FComponent;
    };
}