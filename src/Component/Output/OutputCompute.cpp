#include "Output.hpp"
#include "utils.hpp"

TriState Output::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(std::exception());
    if (this->_isComputing == true)
        return TriState::UNDEFINED;
    this->_isComputing = true;
    TriState val = this->getLinkedValue(1);
    this->_isComputing = false;
    return val;
}
