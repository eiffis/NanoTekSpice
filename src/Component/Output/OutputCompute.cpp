#include "Output.hpp"
#include "utils.hpp"

TriState Output::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(std::exception());
    return this->getLinkedValue(1);;
}
