#include <criterion/criterion.h>
#include <memory>
#include "FactoryComponent.hpp"
#include "Input.hpp"
#include "Clock.hpp"
#include "Icomponent.hpp"

Test(Factory, create_input_check_dynamic_cast) {
    ComponentF::FactoryComponent factory;
    std::unique_ptr<nts::AComponent> component = factory.GetComponent("input", "input_test");

    cr_assert_not_null(component.get(), "ERROR");
    cr_assert_str_eq(component->getName().c_str(), "input_test", "ERROR");

    Input* inputPtr = dynamic_cast<Input*>(component.get());
    cr_assert_not_null(inputPtr, "ERROR");

    Clock* clockPtr = dynamic_cast<Clock*>(component.get());
    cr_assert_null(clockPtr, "clock error");
}

Test(Factory, create_unknown_component) {
    ComponentF::FactoryComponent factory;
    std::unique_ptr<nts::AComponent> component = factory.GetComponent("Null", "NULL");
    cr_assert_null(component.get(), "ERROR not null");
}