#include "Shell.hpp"
#include "utils.hpp"

void Shell::inputValue()
{
    std::cout << "input utilisateur :" << _inputCommand << std::endl;
    std::vector<std::string> args = Utils::split(_inputCommand, '=');

    for (size_t i = 0; i < args.size(); i++){
        std::cout << "arg :" << args[i] << std::endl;
    }
    return;
}
