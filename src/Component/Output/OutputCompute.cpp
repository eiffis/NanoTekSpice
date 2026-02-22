#include "Output.hpp"
#include "utils.hpp"

TriState Output::compute(size_t pin)
{
    Log::Logger::debug("compute outp");
    if (pin > this->pinTab.size())
        throw(std::exception());
    if (this->_isComputing == true){
        Log::Logger::debug("output already computing");
        return TriState::UNDEFINED;
    }
    this->_isComputing = true;
    TriState val = this->getLinkedValue(1);
    this->_isComputing = false;
    Utils::displayTristate(val, 1);
    return val;
}
