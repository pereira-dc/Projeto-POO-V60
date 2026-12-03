#ifndef V60_MOEDORMANUAL_HPP
#define V60_MOEDORMANUAL_HPP

#include "v60/EquipamentoCafe.hpp"
#include "v60/Calibravel.hpp"
#include "v60/ContadorDeInstancias.hpp"
#include <string>

class MoedorManual final : public EquipamentoCafe,
                           public Calibravel,
                           public ContadorDeInstancias<MoedorManual> {
private:
    int cliques;

public:
    static constexpr int MIN_CLIQUES = 0;
    static constexpr int MAX_CLIQUES = 300;

    MoedorManual(std::string marca, double gramas, int cliquesIniciais);
    ~MoedorManual() override = default;

    std::string tipo() const override;
    std::string detalheTecnico() const override;
    double calcularIndice() const override;

    void ajustarCliques(int novosCliques) override;
    int lerCliques() const override;

    MoedorManual& operator+=(int deltaCliques);
};

#endif
