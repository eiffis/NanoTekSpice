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

    protected:
        int count = 0;
        std::unique_ptr<IComponent> _innerSelf;
        std::map<size_t, std::pair<IComponent *, size_t>> _internConnection;
    };
}