#include "Shell.hpp"

void Shell::executeCommand(std::string &command)
{
    auto exist = CommandName.find(command);

    if (exist != CommandName.end())
        exist->second();
    else {
        helper();
    }
}
