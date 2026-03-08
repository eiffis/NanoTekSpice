#pragma once

#include <vector>
#include <string>
#include <memory>
#include <map>
#include <functional>
#include <optional>
#include <utility>
#include "Error.hpp"

#include "logger.hpp"
//#include "nano.hpp"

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
    class AComponent;

    class IComponent {
        public:
            virtual ~IComponent() = default;
            virtual void simulate(size_t tick) = 0;
            virtual TriState compute(size_t pin) = 0;
            virtual void setLink(size_t pin, std::unique_ptr<IComponent> &other, size_t otherPin) = 0;
            virtual void setPin(size_t pin, TriState value) = 0;
            virtual std::string getName() const = 0;
            virtual std::string getType() const = 0;
            virtual size_t getLastTick() const = 0;
            virtual const std::vector<std::unique_ptr<IComponent>> &getSubComponent() const = 0;
            virtual TriState getPinValue(size_t pinIndex) const = 0;
            virtual TriState getLinkedValue(size_t pin) = 0;
    };

    typedef struct pin_s{
        PinState pinState;
        TriState value = TriState::UNDEFINED;
        
        std::pair<std::optional<std::reference_wrapper<std::unique_ptr<IComponent>>>, size_t> ExternConnection = {std::nullopt, 0};
    } pin_t;

    class AComponent : public IComponent {
        public:
            virtual ~AComponent() = default;
            std::string getType() const override { return type; }
            std::string getName() const override { return name; }
            const std::vector<std::unique_ptr<IComponent>> &getSubComponent() const override {
                return subComponents;
            }
            TriState getPinValue(size_t pinIndex) const override {
                if (pinIndex > pinTab.size())
                    throw nts::Error("Out of bounds: Get Pin Value");
                return pinTab[GETPIN(pinIndex)].value;
            }
            size_t getLastTick() const override { return _lastTick; }
            
            TriState getState(size_t pin) { return pinTab.at(GETPIN(pin)).value; }
            void setLink(size_t pin, std::unique_ptr<IComponent> &other, size_t otherPin) override {
                if (GETPIN(pin) >= pinTab.size())
                    throw nts::Error("Out of bounds: Set Link");
                pinTab[GETPIN(pin)].ExternConnection = std::make_pair(std::ref(other), otherPin);
            }

            TriState getLinkedValue(size_t pin) override
            {
                size_t linkedPin = GETPIN(pin);
                
                if (pinTab[linkedPin].value != TriState::UNDEFINED){
                    Log::Logger::debug("intern value set");
                    return pinTab[linkedPin].value;
                }

                if (pinTab[linkedPin].ExternConnection.first.has_value()){
                    std::unique_ptr<nts::IComponent> &linkedComponent = pinTab[linkedPin].ExternConnection.first.value().get();
                    size_t linkedComponentPin = pinTab[linkedPin].ExternConnection.second;
                    TriState val = linkedComponent->compute(linkedComponentPin);
                    return val;
                }
                //Log::Logger::warning("Get linked value failed:no component pin link:" + std::to_string(pin));
                return TriState::UNDEFINED;
            }

            void setPin(size_t pin, TriState value) override {
                pinTab[GETPIN(pin)].value = value;
            };
    
        protected:
            AComponent(const std::string &nameComponent) :
                name(nameComponent){};

            bool _isComputing = false;
            const std::string name;
            std::string type;
            size_t _lastTick = 0;
            std::vector<pin_t> pinTab;
            std::vector<std::unique_ptr<IComponent>> subComponents;
    };
}