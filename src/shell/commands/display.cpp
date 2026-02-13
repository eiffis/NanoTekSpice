#include "Shell.hpp"
#include "nano.hpp"

void Shell::display()
{    
    nts::IComponent &compo = _system.getComponent();
    const std::vector<std::unique_ptr<nts::IComponent>> &subComponent = compo.getSubComponent();

    std::cout << "tick: " << _system.getTick() << std::endl;
    std::cout << "input(s): "<< std::endl;
    
    if (compo.getName() == "input"){
        std::cout << static_cast<int>(compo.getPinValue(0)) << std::endl;
    }
    for (size_t i = 0; i < subComponent.size(); i++){
        if (subComponent[i].get()->getType() == "input"){
            std::cout << subComponent[i].get()->getName() << ": " << static_cast<int>(subComponent[i].get()->getPinValue(0)) << std::endl;
        }
    }
    std::cout << "output(s): "<< std::endl;
    if (compo.getName() == "output"){
        std::cout << static_cast<int>(compo.getPinValue(0)) << std::endl;
    }
    for (size_t i = 0; i < subComponent.size(); i++){
        if (subComponent[i].get()->getType() == "output"){
            std::cout << subComponent[i].get()->getName() << ": " << static_cast<int>(subComponent[i].get()->getPinValue(0)) << std::endl;
        }
    }
}
