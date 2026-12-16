#ifndef V60_RECEITA_HPP
#define V60_RECEITA_HPP

#include "v60/Motivo.hpp"
#include <string>
#include <variant>

struct Receita {
    double gramas;
    double aguaMl;
    int cliques;
};

std::variant<Receita, MotivoRecusa> interpretarReceita(double gramas, double aguaMl, int cliques);
Receita exigirReceita(double gramas, double aguaMl, int cliques);

// texto da resposta do interpretarReceita (o terminal e a janela usam o mesmo)
std::string textoDaResposta(const std::variant<Receita, MotivoRecusa>& resposta);
std::string textoDaResposta(const Receita& receita);

#endif
