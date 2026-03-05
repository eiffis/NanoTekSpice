#pragma once
#include <cerrno>
#include <cstring>
#include <string>

namespace nts {
    class Error : public std::exception{
        public:
            Error(std::string error) {
                this->_errorMessage = error;
            }
            ~Error() = default;
                const char *what() const noexcept override {
                    return _errorMessage.c_str();
                }
        private:
            std::string _errorMessage;
    };
}
