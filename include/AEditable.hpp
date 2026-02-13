#pragma once
#include "Icomponent.hpp"

namespace nts {
    class AEditable : public nts::AComponent {
        public : 
            virtual ~AEditable() = default;
            void setValue(std::string value){
                if (value == "0")
                    this->pinTab[0].value = TriState::FALSE;
                if (value == "1")
                    this->pinTab[0].value = TriState::TRUE;
            }
        protected:
            AEditable(const std::string &nameComponent) :
                AComponent(nameComponent)
            {}
    };
}