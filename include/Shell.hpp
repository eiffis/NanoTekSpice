#pragma once

#include <iostream>
#include <vector>
#include <functional>
#include <map>
#include "nano.hpp"

class Shell {
    public:
        void run();
        Shell();

    private:
        std::map<std::string, std::function<void()>> CommandName;
        nts::Nano _system;
        void display();
        void loop();
        void inputValue();
        void simulate();
        void exit();
        void helper();
        void executeCommand(std::string &commmand);
        std::string _component;
};
