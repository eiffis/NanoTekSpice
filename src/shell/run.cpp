#include "Shell.hpp"
#include <bits/stdc++.h>
#include <functional>

void Shell::run()
{
    std::string cmdName;

    while(1) {
        std::cout << "> ";
        if (std::cin.eof()){
        
            throw std::runtime_error("(CTRL+D)");
        }
        if (!getline(std::cin, cmdName))
            break;
        executeCommand(cmdName);  
    }
}
