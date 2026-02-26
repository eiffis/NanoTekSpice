#pragma once


#include "FactoryBluePrint.hpp"
#include "Icomponent.hpp"

#include <vector>
#include <map>
#include <functional>


namespace ComponentF{
    using FnctAComp  = std::function<std::unique_ptr<nts::IComponent>(const std::string &name)>;
    class FactoryComponent;
    
    class FactoryCircuit
    {
        public:
            FactoryCircuit()
            {
                /*Elementary components:*/
                this->loadFromFile("./src/BluePrintNTS/buffer.nts");
                this->loadFromFile("./src/BluePrintNTS/and.nts");
                this->loadFromFile("./src/BluePrintNTS/or.nts");
                this->loadFromFile("./src/BluePrintNTS/xor.nts");
                this->loadFromFile("./src/BluePrintNTS/not.nts");
                this->loadFromFile("./src/BluePrintNTS/nand.nts");
                /*Gates components*/
                this->loadFromFile("./src/BluePrintNTS/4001.nts");
                this->loadFromFile("./src/BluePrintNTS/4011.nts");
                this->loadFromFile("./src/BluePrintNTS/4030.nts");
                this->loadFromFile("./src/BluePrintNTS/4069.nts");
                this->loadFromFile("./src/BluePrintNTS/4071.nts");
                this->loadFromFile("./src/BluePrintNTS/4081.nts");
                /*Advanced components*/
                this->loadFromFile("./src/BluePrintNTS/4008.nts");
                this->loadFromFile("./src/BluePrintNTS/4512.nts");
                this->loadFromFile("./src/BluePrintNTS/4514.nts");
            }
            void loadFromFile(std::string path);
            std::unique_ptr<nts::IComponent> createCircuitFromeBluePrint(std::string& type, const std::string& name);
            std::vector<std::unique_ptr<nts::IComponent>> CreateSubComponent(std::map<std::string, std::string> SubComponentName);

        private:
            BluePrintRegistry bluePrintRegistry;
            BluePrintParser bluePrintParser;
    };

    class FactoryComponent
    {
        public:
            FactoryComponent();
            std::unique_ptr<nts::IComponent> GetComponent(std::string type, const std::string &name);
        private:
            std::map<std::string, FnctAComp> CompRegistry;
    };
}

