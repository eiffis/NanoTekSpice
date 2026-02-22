#include "Shell.hpp"
#include "nano.hpp"
#include <algorithm>

void Shell::display()
{    
    auto &subComponents = _system.getComponent().getSubComponent();

    std::vector<nts::IComponent*> inputs;
    std::vector<nts::IComponent*> outputs;

    for (auto &comp : subComponents) {
        std::string type = comp->getType();

        if (type == "input" || type == "clock")
            inputs.push_back(comp.get());
        else if (type == "output"){
            outputs.push_back(comp.get());
            comp->compute(1);
        }
    }

    auto sortByAscii = [](nts::IComponent* a, nts::IComponent* b) {
        return a->getName() < b->getName();
    };

    std::sort(inputs.begin(), inputs.end(), sortByAscii);
    std::sort(outputs.begin(), outputs.end(), sortByAscii);


    auto convertPintoString = [](int pin) -> std::string {
        if (pin == -1)
            return "U";
        return std::to_string(pin);
    };
    std::cout << "tick: " << this->_system.getTick() << std::endl;

    std::cout << "input(s):" << std::endl;
    for (auto* in : inputs) {
        std::cout << "  " << in->getName() << ": " << convertPintoString(static_cast<int>(in->getPinValue(1))) << std::endl;
    }

    std::cout << "output(s):" << std::endl;
    for (auto* out : outputs) {
        std::cout << "  " << out->getName() << ": " << convertPintoString(static_cast<int>(out->getLinkedValue(1))) << std::endl;
    }
}