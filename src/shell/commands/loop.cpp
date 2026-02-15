#include "Shell.hpp"
#include <csignal>

void signal_handler(int signal)
{
    exit(signal);
}

void Shell::loop()
{
    signal(SIGINT, signal_handler);
    while(1) {
        this->simulate();
        this->display();
    }
}
