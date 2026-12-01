#ifndef V60_MOEDORMANUAL_HPP
#define V60_MOEDORMANUAL_HPP

#include "v60/EquipamentoCafe.hpp"
#include "v60/Calibravel.hpp"
#include <string>

class MoedorManual final : public EquipamentoCafe, public Calibravel {
private:
    int cliques;
    static int vivos;
    static int criados;

public:
    static constexpr int MIN_CLIQUES = 0;
    static constexpr int MAX_CLIQUES = 300;

    MoedorManual(std::string marca, double gramas, int cliquesIniciais);
    ~MoedorManual() override;

    std::string tipo() const override;
    std::string detalheTecnico() const override;
    double calcularIndice() const override;

    void ajustarCliques(int novosCliques) override;
    int lerCliques() const override;

    MoedorManual& operator+=(int deltaCliques);

    static int getVivos();
    static int getCriados();
};

#endif
