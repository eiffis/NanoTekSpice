#include <iostream>
#include "logger.hpp"
#include "Icomponent.hpp"
#include "Shell.hpp"
//#include "ParserCmd.hpp"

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


//int main(__attribute_maybe_unused__ int ac, __attribute_maybe_unused__ char **av)
//{
//    ComponentF::FactoryCircuit f;
//    try
//    {
//        f.loadFromFile("./src/BluePrintNTS/and.nts");
//    }
//    catch(const std::exception& e)
//    {
//        std::cerr << e.what() << '\n';
//    }
//    
//    
//}