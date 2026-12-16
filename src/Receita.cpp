#include "v60/Receita.hpp"
#include "v60/Erros.hpp"
#include "v60/MoedorManual.hpp"
#include <sstream>

std::variant<Receita, MotivoRecusa> interpretarReceita(double gramas, double aguaMl, int cliques) {
    if (cliques < MoedorManual::MIN_CLIQUES || cliques > MoedorManual::MAX_CLIQUES) {
        return MotivoRecusa::CliquesForaDoLimite;
    }
    if (gramas <= 0.0) {
        return MotivoRecusa::CafeInsuficiente;
    }
    if (aguaMl <= 0.0) {
        return MotivoRecusa::AguaInsuficiente;
    }
    double razao = aguaMl / gramas;
    if (razao < 10.0 || razao > 20.0) {
        return MotivoRecusa::RazaoForaDoComum;
    }
    return Receita{gramas, aguaMl, cliques};
}

Receita exigirReceita(double gramas, double aguaMl, int cliques) {
    auto resposta = interpretarReceita(gramas, aguaMl, cliques);
    if (const Receita* receita = std::get_if<Receita>(&resposta)) {
        return *receita;
    }
    throw ErroDeConteudo(std::get<MotivoRecusa>(resposta));
}

std::string textoDaResposta(const std::variant<Receita, MotivoRecusa>& resposta) {
    std::ostringstream oss;
    if (const Receita* r = std::get_if<Receita>(&resposta)) {
        oss << "serve (" << r->gramas << "g, " << r->aguaMl << "ml, " << r->cliques << " cliques)";
    } else {
        oss << "recusada, " << descrever(std::get<MotivoRecusa>(resposta));
    }
    return oss.str();
}

std::string textoDaResposta(const Receita& receita) {
    return textoDaResposta(std::variant<Receita, MotivoRecusa>(receita));
}
