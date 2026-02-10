#pragma once
//#include "Icomponent.hpp"
#include <map>
#include <string>
#include <functional>


struct PinRef {
    std::string componentName = "self";
    size_t pin = 0;
};

struct Connection {
    PinRef from;
    PinRef to;
};

enum class PinState;

class BluePrint{
    public:
        BluePrint() = default;
        ~BluePrint() = default;
    
        std::string type;

        std::map<std::string, std::string> subComponents;
        std::vector<Connection> PinLink;
        std::vector<std::pair<size_t, PinState>> ExposePin;
    };