#include "v60/CoadorV60.hpp"
#include <sstream>
#include <utility>
#include <iomanip>

int CoadorV60::vivos = 0;
int CoadorV60::criados = 0;

CoadorV60::CoadorV60(std::string modelo, std::string nomeGrao, double gramas, double agua)
    : EquipamentoCafe(std::move(modelo), gramas),
      grao(std::move(nomeGrao)),
      aguaMl(agua > 0.0 ? agua : 250.0) {
    vivos++;
    criados++;
}

CoadorV60::~CoadorV60() {
    vivos--;
}

std::string CoadorV60::tipo() const {
    return "Coador V60";
}

std::string CoadorV60::detalheTecnico() const {
    std::ostringstream oss;
    oss << "grao: " << grao << ", agua: " << std::fixed << std::setprecision(0) << aguaMl << "ml";
    return oss.str();
}

double CoadorV60::calcularIndice() const {
    return aguaMl / massaGrao;
}

int CoadorV60::getVivos() {
    return vivos;
}

int CoadorV60::getCriados() {
    return criados;
}
