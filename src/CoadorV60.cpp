#include "v60/CoadorV60.hpp"
#include <iomanip>
#include <sstream>
#include <utility>

CoadorV60::CoadorV60(std::string modelo, std::string nomeGrao, double gramas, double agua)
    : EquipamentoCafe(std::move(modelo), gramas),
      grao(std::move(nomeGrao)),
      aguaMl(agua > 0.0 ? agua : 250.0) {}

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
