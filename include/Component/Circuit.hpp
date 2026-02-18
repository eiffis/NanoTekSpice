#pragma once
#include "Icomponent.hpp"
#include "nano.hpp"

namespace nts {

    class Circuit : public AComponent {
    public:
        Circuit(const std::string &name, const BluePrint &bp, std::string &type);

        virtual ~Circuit();

        void simulate(size_t tick) override;
        TriState compute(size_t pin) override;
        size_t addSubComponent(std::unique_ptr<IComponent> component){};

        void addInternalLink(size_t pin, size_t subComponentId, size_t subComponentPin){};

    protected:
        std::unique_ptr<IComponent> _innerSelf;
        std::vector<std::unique_ptr<IComponent>> _subComponents;
        std::map<size_t, std::pair<IComponent *, size_t>> _internConnection;
    };
}