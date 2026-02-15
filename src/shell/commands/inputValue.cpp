#include "Shell.hpp"
#include "utils.hpp"

void Shell::inputValue()
{
    std::vector<std::string> args = Utils::split(_inputCommand, '=');
    nts::AEditable *editable;

    if (args.size() < 2){
       Log::Logger::warning("Invalid arguments for inputValue command");
       return;
    }
    if (_system.getComponent().getName() == args[0]){
        editable = dynamic_cast<nts::AEditable*>(&_system.getComponent());
        if (editable != nullptr){
            editable->setValue(args[1]);
        }
    } else {
        for (size_t i = 0; i < _system.getComponent().getSubComponent().size(); i++){
            if (_system.getComponent().getSubComponent()[i].get()->getName() == args[0]){
                editable = dynamic_cast<nts::AEditable*>(&_system.getComponent());
                if (editable != nullptr){
                    editable->setValue(args[1]);
                }
            }
        }
    }
    return;
}
