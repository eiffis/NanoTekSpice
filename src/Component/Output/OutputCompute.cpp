#include "Output.hpp"
#include "utils.hpp"

TriState Output::compute(size_t pin)
{
    if (pin > this->pinTab.size())
        throw(std::runtime_error("out compute"));
    if (INFINITE_LOOP(this->count)){
        Log::Logger::debug("output already computing");
        return TriState::UNDEFINED;
    }
    this->count++;
    TriState val = this->getLinkedValue(1);
    this->count--;
    Utils::displayTristate(val, 1);
    return val;
}
