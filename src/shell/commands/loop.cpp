#include "Shell.hpp"
#include <csignal>

sig_atomic_t stop = 1;

void signal_handler(__attribute_maybe_unused__ int signal)
{
    stop = 0;
}

void Shell::loop()
{
    signal(SIGINT, signal_handler);
    while(stop) {
        this->simulate();
        this->display();
    }
    stop = 0;
}
