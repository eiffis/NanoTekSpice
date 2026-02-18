#include <iostream>
#include "logger.hpp"
#include "Icomponent.hpp"
#include "Shell.hpp"
//#include "ParserCmd.hpp"

//int main(__attribute_maybe_unused__ int ac, __attribute_maybe_unused__ char **av)
//{
//    Log::Logger::SetLogLvlStr("DEBUG");
//    Log::Logger::info("Start nano");
//    Shell myShell;
//    try {
//        myShell.run();
//    }
//    catch(const std::exception& e) {
//        Log::Logger::error(e.what());
//    }    
//    
//    return 0;    
//}



//int main(__attribute_maybe_unused__ int ac, __attribute_maybe_unused__ char **av)
//{
//    Log::Logger::SetLogLvlStr("DEBUG");
//    //ComponentF::FactoryCircuit f;
//    ComponentF::FactoryComponent f1;
//    std::unique_ptr<nts::IComponent> Component;
//    try
//    {
//        std::string type = "nor";
//        std::string name = "nor1";
//        Component = f1.GetComponent(type, name);
//        //f.loadFromFile("./src/BluePrintNTS/and.nts");
//        ////Component = f.createCircuitFromeBluePrint(type, name);
//        //std::cout << Component->getName() << std::endl;
//    }
//    catch(const std::exception& e)
//    {
//        std::cerr << e.what() << '\n';
//    }
//}

#include "utils.hpp"

int main(__attribute_maybe_unused__ int ac, __attribute_maybe_unused__ char **av)
{
    Log::Logger::SetLogLvlStr("DEBUG");
    ComponentF::FactoryComponent f1;
    std::unique_ptr<nts::IComponent> Component;
    std::unique_ptr<nts::IComponent> ComponentNor1;
    std::unique_ptr<nts::IComponent> in1;
    std::unique_ptr<nts::IComponent> in2;
    std::unique_ptr<nts::IComponent> out1;
    std::string nor = "nor";
    std::string in = "input";
    std::string out = "output";

    std::string name = "nor1";

    try
    {
        Component       = f1.GetComponent(nor, name);
        ComponentNor1   = f1.GetComponent(nor, name);
        in1             = f1.GetComponent(in, name);
        in2             = f1.GetComponent(in, name);
        out1            = f1.GetComponent(out, name);
        
        in1->setPin(1, TriState::FALSE);
        in2->setPin(1, TriState::TRUE);

        Component->setLink(1, in1, 1);
        Component->setLink(2, in2, 1);

        ComponentNor1->setLink(1, in1, 1);
        ComponentNor1->setLink(2, in2, 1);

        Utils::displayTristate(Component->getLinkedValue(1), 1);
        Utils::displayTristate(Component->getLinkedValue(2), 2);


        Utils::displayTristate(Component->getPinValue(1), 1);
        Utils::displayTristate(Component->getPinValue(2), 2);
        Utils::displayTristate(Component->getPinValue(3), 3);

        Component->simulate(0);
        Component->compute(3);

        ComponentNor1->setLink(1, Component, 3);
        ComponentNor1->setPin(2, TriState::FALSE);

        ComponentNor1->compute(3);

        Utils::displayTristate(Component->getPinValue(1), 1);
        Utils::displayTristate(Component->getPinValue(2), 2);
        Utils::displayTristate(Component->getPinValue(3), 3);
        Utils::displayTristate(ComponentNor1->getPinValue(3), 3);

        //f.loadFromFile("./src/BluePrintNTS/and.nts");
        ////Component = f.createCircuitFromeBluePrint(type, name);
        //std::cout << Component->getName() << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}