#include "Shell.hpp"
#include "nano.hpp"

void Shell::display()
{    
    nts::IComponent &compo = _system.getComponent();
    const std::vector<std::unique_ptr<nts::IComponent>> &subComponent = compo.getSubComponent();

    std::cout << "tick: " << _system.getTick() << std::endl;
    std::cout << "input(s): "<< std::endl; // Là en gros faut parcourir toutes les pin et voir si c'est des inputs puis afficher uniquement les inputs
    for (size_t i = 0; i < subComponent.size(); i++){

    }
    
    std::cout << "output(s): "<< std::endl; // Là en gros faut parcourir toutes les pin et voir si c'est des outputs puis afficher uniquement les outputs
    

}
