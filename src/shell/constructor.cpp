#include "Shell.hpp"
#define A 'a'
#define B 'b'

Shell::Shell(void)
{
    CommandName["display"] = std::bind(&Shell::display, this);
    CommandName["loop"] = std::bind(&Shell::loop, this);
    CommandName["exit"] = std::bind(&Shell::exit, this);
    CommandName["simulate"] = std::bind(&Shell::simulate, this);
    CommandName["="] = std::bind(&Shell::inputValue, this);
}
