#include <iostream>
#include "logger.hpp"
#include "Icomponent.hpp"
//#include "Shell.hpp"
//#include "ParserCmd.hpp"

int main(int ac, char **av)
{
    Log::Logger::SetLogLvlStr("DEBUG");
    Log::Logger::info("Start nano");
    //Shell myShell;
    //ParserCmd::Parser parser(ac, av);
    //try {
    //    parser.InitParser();
    //    parser.BuildConfig();
    //    myShell.run();
    //}
    //catch(const std::exception& e) {
    //    Log::Logger::error(e.what());
    //}    
    //
    return 0;    
}
