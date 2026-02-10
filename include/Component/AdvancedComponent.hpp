#pragma once

#include "nano.hpp"
#include "Icomponent.hpp"

class AdvancedComponent final : public nts::AComponent 
{
    public:
        AdvancedComponent();
        ~AdvancedComponent() override = default;
        TriState compute(size_t pin) override;
        void simulate(size_t tick) override;
};