#ifndef V60_COADORV60_HPP
#define V60_COADORV60_HPP

#include "v60/EquipamentoCafe.hpp"
#include <string>

class CoadorV60 final : public EquipamentoCafe {
private:
    std::string grao;
    double aguaMl;
    static int vivos;
    static int criados;

public:
    CoadorV60(std::string modelo, std::string nomeGrao, double gramas, double agua);
    ~CoadorV60() override;

    std::string tipo() const override;
    std::string detalheTecnico() const override;
    double calcularIndice() const override;

    static int getVivos();
    static int getCriados();
};

#endif
