#include "Shell.hpp"
#include "nano.hpp"

void Shell::simulate()
{
    nts::IComponent &component = _system.getComponent();

    _system.incrementTick();
    component.simulate(_system.getTick());
    for (size_t i = 0; i < component.getSubComponent().size(); i++){
        component.getSubComponent()[i].get()->simulate(_system.getTick());
    }
}
