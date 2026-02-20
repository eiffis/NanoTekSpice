#include <iostream>
#include "logger.hpp"
#include "Icomponent.hpp"
#include "Shell.hpp"


int main(int ac, char **av)
{
    Log::Logger::SetLogLvlStr("DEBUG");
    Log::Logger::info("Start nano");
    if (ac != 2){
        std::cout << "./nanotekspice [file.nts]" << std::endl;
        return 84;
    }
    try {
        Shell myShell(av[1]);
        myShell.run();
    }
    catch(const std::exception& e) {
        Log::Logger::error(e.what());
        return 84;
    }    
    
    return 0;    
}

/*
#include "utils.hpp"

int main()
{
    try
    {
    Log::Logger::SetLogLvl(Log::Logger::DEBUG);
    ComponentF::FactoryComponent f1;
    std::unique_ptr<nts::IComponent> Component;
        
    std::string type = "4081";
    std::string name = "nor1";
    Component = f1.GetComponent(type, name);

    Component->setPin(5, TriState::FALSE);
    Component->setPin(6, TriState::FALSE);
    Utils::displayTristate(Component->compute(4), 4);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}
*/