#include <criterion/criterion.h>
#include <memory>
#include "FactoryComponent.hpp"
#include "Input.hpp"
#include "Clock.hpp"
#include "Icomponent.hpp"

Test(Factory, create_input_check_dynamic_cast) {
    ComponentF::FactoryComponent factory;
    std::unique_ptr<nts::IComponent> component = factory.GetComponent("input", "input_test");

    cr_assert_not_null(component.get(), "ERROR");
    cr_assert_str_eq(component->getName().c_str(), "input_test", "ERROR");

    Input* inputPtr = dynamic_cast<Input*>(component.get());
    cr_assert_not_null(inputPtr, "ERROR");

    Clock* clockPtr = dynamic_cast<Clock*>(component.get());
    cr_assert_null(clockPtr, "clock error");
}

Test(Factory, create_unknown_component) {
    ComponentF::FactoryComponent factory;
    std::unique_ptr<nts::IComponent> component = factory.GetComponent("Null", "NULL");
    cr_assert_null(component.get(), "ERROR not null");
}

#include "utils.hpp"

Test(Component, create_nor_set_value_and_simulate)
{
        ComponentF::FactoryComponent f1;
        std::unique_ptr<nts::IComponent> Component;
        
        std::string type = "nor";
        std::string name = "nor1";
        Component = f1.GetComponent(type, name);
        
        //Utils::displayTristate(Component->getPinValue(1), 1);
        //Utils::displayTristate(Component->getPinValue(2), 2);
                
        Component->setPin(1, TriState::TRUE);
        Component->setPin(2, TriState::FALSE);
        
        //Utils::displayTristate(Component->getPinValue(1), 1);
        //Utils::displayTristate(Component->getPinValue(2), 2);
        
        
        //Utils::displayTristate(Component->getPinValue(3), 3);
        
        Component->simulate(0);
        
        //Utils::displayTristate(Component->getPinValue(3), 3);
}

#include "Gate.hpp"

Test(NorGate, logic_truth_table) {
    ComponentF::FactoryComponent f1;
    std::unique_ptr<nts::IComponent> nor;
        
    std::string type = "nor";
    std::string name = "nor1";
    nor = f1.GetComponent(type, name);
    
    nor->setPin(1, TriState::TRUE);
    nor->setPin(2, TriState::TRUE);
    cr_assert_eq(nor->compute(3), TriState::FALSE);

    nor->setPin(1, TriState::FALSE);
    nor->setPin(2, TriState::FALSE);
    cr_assert_eq(nor->compute(3), TriState::TRUE);
}