#include "Shell.hpp"

void Shell::executeCommand(std::string &command)
{
    auto exist = CommandName.find(command);

    if (command.find('=') != std::string::npos){
        exist = CommandName.find("=");
    }
    if (exist != CommandName.end()){
        _inputCommand = command;
        exist->second();
    } else {
        helper();
    }
}
