#pragma once
#include "Icomponent.hpp"

namespace nts {
    class AEditable : public nts::AComponent {
        public : 
            virtual ~AEditable() = default;
            void setValue(std::string value){
                if (value == "0")
                    nextInput= TriState::FALSE;
                if (value == "1")
                    nextInput = TriState::TRUE;
                if (value == "U")
                    nextInput = TriState::UNDEFINED;
            }
        protected:
            AEditable(const std::string &nameComponent) :
                AComponent(nameComponent)
            {}

            TriState nextInput = TriState::UNDEFINED;
    };
}