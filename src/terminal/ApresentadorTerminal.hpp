#ifndef V60_APRESENTADORTERMINAL_HPP
#define V60_APRESENTADORTERMINAL_HPP

#include "v60/Apresentador.hpp"
#include <iostream>

// o terminal cumpre o contrato Apresentador imprimindo no cout
class ApresentadorTerminal final : public Apresentador {
public:
    void mostrarMensagem(const std::string& texto) override {
        std::cout << texto << std::endl;
    }
};

#endif
