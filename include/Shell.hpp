#pragma once

#include <iostream>
#include <vector>
#include <functional>
#include <map>

class Shell {
    public:
        void run();
        Shell();

    private:
        std::map<std::string, std::function<void()>> CommandName;
        void display();
        void loop();
        void inputValue();
        void simulate();
        void exit();
        void helper();
        void executeCommand(std::string &commmand);
};
