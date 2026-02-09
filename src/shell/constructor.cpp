#include "Shell.hpp"

Shell::Shell(void)
{
    CommandName["display"] = std::bind(&Shell::display, this);
    CommandName["loop"] = std::bind(&Shell::loop, this);
    CommandName["exit"] = std::bind(&Shell::exit, this);
    CommandName["simulate"] = std::bind(&Shell::simulate, this);
    CommandName["input=value"] = std::bind(&Shell::inputValue, this);
}
