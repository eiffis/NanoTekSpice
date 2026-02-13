#pragma once


#include "FactoryBluePrint.hpp"
#include "Icomponent.hpp"
#include <map>
#include <functional>


namespace ComponentF{
    using FnctAComp  = std::function<std::unique_ptr<nts::IComponent>(const std::string &name)>;
    class FactoryComponent;
    
    class FactoryCircuit
    {
        public:
            FactoryCircuit() = default;
            void loadFromFile(std::string path);
            std::unique_ptr<nts::IComponent> createCircuitFromeBluePrint(const std::string& type, const std::string& name);

        private:
            BluePrintRegistry bluePrintRegistry;
            BluePrintParser bluePrintParser;
    };

    class FactoryComponent
    {
        public:
            FactoryComponent(const std::string &name);
            FactoryComponent() = default;
            std::unique_ptr<nts::IComponent> GetComponent(std::string type, std::string name);
        private:
            std::map<std::string, FnctAComp> CompRegistry;
    };
}

