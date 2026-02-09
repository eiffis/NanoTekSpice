#pragma once

#include "FactoryBluePrint.hpp"
#include <map>
#include <functional>


namespace ComponentF{
    using FnctAComp  = std::function<std::unique_ptr<nts::AComponent>()>;
    class FactoryComponent;
    
    class AdvancedCompFactory
    {
        public:
            AdvancedCompFactory(FactoryComponent &F) : GeneralFactory(F){};
            std::unique_ptr<nts::AComponent> create(const std::string& type, const std::string& name){return nullptr;};
            void loadFromFile(std::string &path);
        private:
            FactoryComponent &GeneralFactory;
            BluePrintRegistry bluePrintRegistry;
            
    };

    class FactoryComponent
    {
        public:
            FactoryComponent();
            void loadFromFile(std::string path);
            std::unique_ptr<nts::AComponent> GetComponent(std::string type, std::string name);
        private:
            std::map<std::string, FnctAComp> CompRegistry;
            AdvancedCompFactory ACFactory;
    };
}

