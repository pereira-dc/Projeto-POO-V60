#ifndef V60_ERROS_HPP
#define V60_ERROS_HPP

#include "v60/Motivo.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>

class ErroCafe : public std::runtime_error {
public:
    explicit ErroCafe(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

class ErroDeConteudo final : public ErroCafe {
private:
    MotivoRecusa causa;

public:
    explicit ErroDeConteudo(MotivoRecusa motivoRecusa)
        : ErroCafe("receita recusada: " + std::string(descrever(motivoRecusa))),
          causa(motivoRecusa) {}

    MotivoRecusa motivo() const { return causa; }
};

class ErroDeAcesso final : public ErroCafe {
private:
    std::size_t posicao;

public:
    explicit ErroDeAcesso(std::size_t posicaoPedida)
        : ErroCafe("nao existe equipamento na posicao " + std::to_string(posicaoPedida)),
          posicao(posicaoPedida) {}

    std::size_t indice() const { return posicao; }
};

#endif
