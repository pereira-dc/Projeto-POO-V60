#ifndef V60_EQUIPAMENTOCAFE_HPP
#define V60_EQUIPAMENTOCAFE_HPP

#include <ostream>
#include <string>

class EquipamentoCafe {
protected:
    std::string nome;
    double massaGrao;

public:
    EquipamentoCafe(std::string nomeEquipamento, double gramas);
    virtual ~EquipamentoCafe() = default;

    EquipamentoCafe(const EquipamentoCafe&) = delete;
    EquipamentoCafe& operator=(const EquipamentoCafe&) = delete;

    std::string resumoPreparo() const;

    virtual std::string tipo() const = 0;
    virtual std::string detalheTecnico() const = 0;
    virtual double calcularIndice() const = 0;
};

std::ostream& operator<<(std::ostream& os, const EquipamentoCafe& eq);

#endif
