#ifndef V60_RECEITA_HPP
#define V60_RECEITA_HPP

#include "v60/Motivo.hpp"
#include <variant>

struct Receita {
    double gramas;
    double aguaMl;
    int cliques;
};

std::variant<Receita, MotivoRecusa> interpretarReceita(double gramas, double aguaMl, int cliques);
Receita exigirReceita(double gramas, double aguaMl, int cliques);

#endif
