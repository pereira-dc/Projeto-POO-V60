#ifndef V60_APRESENTADOR_HPP
#define V60_APRESENTADOR_HPP

#include <string>

// contrato: quem sabe mostrar uma mensagem ao usuario (terminal, janela...)
class Apresentador {
public:
    virtual ~Apresentador() = default;
    virtual void mostrarMensagem(const std::string& texto) = 0;
};

#endif
