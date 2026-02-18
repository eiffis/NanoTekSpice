#include <iostream>
#include "logger.hpp"
#include "Icomponent.hpp"
#include "Shell.hpp"

int main(__attribute_maybe_unused__ int ac, __attribute_maybe_unused__ char **av)
{
    Log::Logger::SetLogLvlStr("DEBUG");
    Log::Logger::info("Start nano");
    Shell myShell;
    try {
        myShell.run();
    }
    catch(const std::exception& e) {
        Log::Logger::error(e.what());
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

    Component->setPin(5, TriState::TRUE);
    Component->setPin(6, TriState::TRUE);
    Utils::displayTristate(Component->compute(4), 4);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}
*/