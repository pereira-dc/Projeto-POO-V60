#include "v60/MoedorManual.hpp"
#include <string>
#include <utility>

int MoedorManual::vivos = 0;
int MoedorManual::criados = 0;

MoedorManual::MoedorManual(std::string marca, double gramas, int cliquesIniciais)
    : EquipamentoCafe(std::move(marca), gramas), cliques(100) {
    ajustarCliques(cliquesIniciais);
    vivos++;
    criados++;
}

MoedorManual::~MoedorManual() {
    vivos--;
}

std::string MoedorManual::tipo() const {
    return "Moedor";
}

std::string MoedorManual::detalheTecnico() const {
    return "regulagem: " + std::to_string(cliques) + " cliques";
}

double MoedorManual::calcularIndice() const {
    return static_cast<double>(cliques) / massaGrao;
}

void MoedorManual::ajustarCliques(int novosCliques) {
    if (novosCliques >= MIN_CLIQUES && novosCliques <= MAX_CLIQUES) {
        cliques = novosCliques;
    }
}

int MoedorManual::lerCliques() const {
    return cliques;
}

MoedorManual& MoedorManual::operator+=(int deltaCliques) {
    ajustarCliques(cliques + deltaCliques);
    return *this;
}

int MoedorManual::getVivos() {
    return vivos;
}

int MoedorManual::getCriados() {
    return criados;
}
