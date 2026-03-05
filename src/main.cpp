#include <iostream>
#include "logger.hpp"
#include "Icomponent.hpp"
#include "Shell.hpp"


int main(int ac, char **av)
{
    Log::Logger::SetLogLvlStr("ERROR");
    Log::Logger::info("Start nano");
    if (ac != 2){
        std::cerr << "./nanotekspice [file.nts]" << std::endl;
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
