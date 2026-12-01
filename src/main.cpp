#include "v60/contrato.hpp"
#include "v60/BancadaCafe.hpp"
#include "v60/CoadorV60.hpp"
#include "v60/MoedorManual.hpp"
#include <iostream>
#include <memory>
#include <vector>

int main() {
    std::cout << "=== 1. o acervo polimorfico ===" << std::endl;
    {
        std::vector<std::unique_ptr<EquipamentoCafe>> acervo;
        acervo.push_back(std::make_unique<MoedorManual>("Timemore C3", 15.0, 90));
        acervo.push_back(std::make_unique<CoadorV60>("Hario V60 02", "Bourbon", 15.0, 250.0));
        acervo.push_back(std::make_unique<CoadorV60>("Hario V60 01", "Geisha", 16.0, 240.0));

        for (const auto& item : acervo) {
            std::cout << *item << std::endl;
        }

        std::cout << "=== 2. os operadores ===" << std::endl;
        MoedorManual moedorTeste("Timemore C3", 15.0, 100);
        std::cout << "antes: " << moedorTeste << std::endl;
        moedorTeste += 20;
        std::cout << "depois (+= 20): " << moedorTeste << std::endl;

        BancadaCafe bancada;
        bancada.adicionar(std::make_unique<CoadorV60>("V60 Ceramica", "Sidamo", 15.0, 250.0));
        std::cout << "bancada[0]: " << bancada.obter(0) << std::endl;

        std::cout << "=== 3. os contadores ===" << std::endl;
        int vivosAgora = MoedorManual::getVivos() + CoadorV60::getVivos();
        int criadosTotal = MoedorManual::getCriados() + CoadorV60::getCriados();
        std::cout << "dentro do escopo:" << std::endl;
        std::cout << "vivos=" << vivosAgora << " criados=" << criadosTotal << std::endl;
    }

    int vivosFinal = MoedorManual::getVivos() + CoadorV60::getVivos();
    std::cout << "depois do escopo:" << std::endl;
    std::cout << "vivos=" << vivosFinal << std::endl;

    return 0;
}
