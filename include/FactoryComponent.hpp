#pragma once


#include "FactoryBluePrint.hpp"
#include "Icomponent.hpp"
#include <map>
#include <functional>


namespace ComponentF{
    using FnctAComp  = std::function<std::unique_ptr<nts::IComponent>()>;
    class FactoryComponent;
    
    class FactoryCircuit
    {
        public:
            FactoryCircuit() = default;
            std::unique_ptr<nts::IComponent> GetCircuit(const std::string& type, const std::string& name);
            void loadFromFile(std::string path);

        private:
            std::unique_ptr<nts::IComponent> createCircuitFromeBluePrint();
            BluePrintRegistry bluePrintRegistry;
            BluePrintParser bluePrintParser;
    };

    class FactoryComponent
    {
        public:
            FactoryComponent();
            std::unique_ptr<nts::IComponent> GetComponent(std::string type, std::string name);
        private:
            std::map<std::string, FnctAComp> CompRegistry;
    };
}

