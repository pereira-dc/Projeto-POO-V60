#include "v60/EquipamentoCafe.hpp"
#include <sstream>
#include <utility>
#include <iomanip>

EquipamentoCafe::EquipamentoCafe(std::string nomeEquipamento, double gramas)
    : nome(std::move(nomeEquipamento)), massaGrao(gramas) {}

std::string EquipamentoCafe::resumoPreparo() const {
    std::ostringstream oss;
    oss << "[" << tipo() << "] " << nome
        << " | cafe: " << std::fixed << std::setprecision(1) << massaGrao << "g"
        << " | " << detalheTecnico()
        << " | indice: " << std::setprecision(2) << calcularIndice();
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const EquipamentoCafe& eq) {
    os << eq.resumoPreparo();
    return os;
}
