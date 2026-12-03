#ifndef V60_COADORV60_HPP
#define V60_COADORV60_HPP

#include "v60/EquipamentoCafe.hpp"
#include "v60/ContadorDeInstancias.hpp"
#include <string>

class CoadorV60 final : public EquipamentoCafe,
                        public ContadorDeInstancias<CoadorV60> {
private:
    std::string grao;
    double aguaMl;

public:
    CoadorV60(std::string modelo, std::string nomeGrao, double gramas, double agua);
    ~CoadorV60() override = default;

    std::string tipo() const override;
    std::string detalheTecnico() const override;
    double calcularIndice() const override;
};

#endif
