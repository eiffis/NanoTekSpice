#include "Shell.hpp"
#include "utils.hpp"

void Shell::inputValue()
{
    std::vector<std::string> args = Utils::split(_inputCommand, '=');

    if (args.size() < 2) {
       Log::Logger::warning("Invalid argument: [name]=[value]");
       return;
    }

    auto& components = _system.getComponent().getSubComponent();
    
    for (auto& compPtr : components) {
        if (compPtr->getName() == args[0]) {
            auto *editable = dynamic_cast<nts::AEditable*>(compPtr.get());
            
            if (editable) {
                editable->setValue(args[1]);
                return;
            } else {
                Log::Logger::warning(args[0] + " is not an editable component [Input || Clock]");
                return;
            }
        }
    }

    std::cerr << "Component '" << args[0] << "' not found" << std::endl;
}
