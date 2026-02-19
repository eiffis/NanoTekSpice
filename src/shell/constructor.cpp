#include "Shell.hpp"

Shell::Shell(void)
{
    CommandName["display"] = std::bind(&Shell::display, this);
    CommandName["loop"] = std::bind(&Shell::loop, this);
    CommandName["exit"] = std::bind(&Shell::exit, this);
    CommandName["simulate"] = std::bind(&Shell::simulate, this);
    CommandName["="] = std::bind(&Shell::inputValue, this);
}

Shell::Shell(std::string fileName)  :
    _system(fileName)
{
    CommandName["display"] = std::bind(&Shell::display, this);
    CommandName["loop"] = std::bind(&Shell::loop, this);
    CommandName["exit"] = std::bind(&Shell::exit, this);
    CommandName["simulate"] = std::bind(&Shell::simulate, this);
    CommandName["="] = std::bind(&Shell::inputValue, this);
}