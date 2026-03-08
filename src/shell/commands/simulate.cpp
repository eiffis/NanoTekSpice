#include "Shell.hpp"
#include "nano.hpp"

void Shell::simulate()
{
    nts::IComponent &component = _system.getComponent();

    //std::cerr << "Simulate Shell" << std::endl;

    _system.incrementTick();
    component.simulate(_system.getTick());

    //std::cerr << "Simulate Shell2" << std::endl;

    auto &subComponents = component.getSubComponent();

    for (size_t i = 0; i < subComponents.size(); i++){
       subComponents[i]->simulate(_system.getTick());
    }

    for (size_t i = 0; i < subComponents.size(); i++) {
        if (subComponents[i]->getType() == "output") {
            subComponents[i]->compute(1);
        }
    }
}