#include "v60/contrato.hpp"
#include "v60/BancadaCafe.hpp"
#include "v60/CoadorV60.hpp"
#include "v60/Erros.hpp"
#include "v60/Historico.hpp"
#include "v60/MoedorManual.hpp"
#include "v60/Receita.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <variant>
#include <vector>

static void mostrarResposta(const std::string& legenda, double gramas, double agua, int cliques) {
    auto resposta = interpretarReceita(gramas, agua, cliques);
    if (const Receita* r = std::get_if<Receita>(&resposta)) {
        std::cout << legenda << ": serve (" << r->gramas << "g, " << r->aguaMl
                  << "ml, " << r->cliques << " cliques)" << std::endl;
    } else {
        std::cout << legenda << ": recusada, " << descrever(std::get<MotivoRecusa>(resposta)) << std::endl;
    }
}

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
        int vivosAgora = MoedorManual::vivos + CoadorV60::vivos;
        int criadosTotal = MoedorManual::criados + CoadorV60::criados;
        std::cout << "dentro do escopo:" << std::endl;
        std::cout << "vivos=" << vivosAgora << " criados=" << criadosTotal << std::endl;
    }

    int vivosFinal = MoedorManual::vivos + CoadorV60::vivos;
    std::cout << "depois do escopo:" << std::endl;
    std::cout << "vivos=" << vivosFinal << std::endl;

    std::cout << "=== 4. os templates ===" << std::endl;
    {
        Historico<int> cliquesUsados(3);
        cliquesUsados.registrar(90);
        cliquesUsados.registrar(110);
        cliquesUsados.registrar(130);
        cliquesUsados.registrar(150);
        Historico<std::string> graosUsados(3);
        graosUsados.registrar("Bourbon");
        graosUsados.registrar("Geisha");
        graosUsados.registrar("Sidamo");

        if (auto u = cliquesUsados.ultimo()) {
            std::cout << "Historico<int>: ultimo=" << *u << " | " << cliquesUsados.resumo() << std::endl;
        }
        if (auto u = graosUsados.ultimo()) {
            std::cout << "Historico<string>: ultimo=" << *u << " | " << graosUsados.resumo() << std::endl;
        }

        MoedorManual moedor("Timemore C3", 15.0, 120);
        CoadorV60 coador1("Hario V60 02", "Bourbon", 15.0, 250.0);
        CoadorV60 coador2("Hario V60 01", "Geisha", 16.0, 240.0);
        std::cout << "Moedor: vivos=" << MoedorManual::vivos << " criados=" << MoedorManual::criados << std::endl;
        std::cout << "Coador: vivos=" << CoadorV60::vivos << " criados=" << CoadorV60::criados << std::endl;
    }

    std::cout << "=== 5. os erros ===" << std::endl;
    mostrarResposta("receita boa", 15.0, 250.0, 90);
    mostrarResposta("receita com 350 cliques", 15.0, 250.0, 350);
    mostrarResposta("receita com 0g de cafe", 0.0, 250.0, 90);
    mostrarResposta("receita com 500ml de agua", 15.0, 500.0, 90);

    Historico<int> vazio(3);
    if (auto u = vazio.ultimo()) {
        std::cout << "historico vazio: ultimo=" << *u << std::endl;
    } else {
        std::cout << "historico vazio: sem ultimo (nullopt)" << std::endl;
    }

    std::cout << "a mesma entrada (350 cliques) nas duas funcoes:" << std::endl;
    mostrarResposta("  interpretarReceita", 15.0, 250.0, 350);
    try {
        exigirReceita(15.0, 250.0, 350);
    } catch (const ErroDeConteudo& e) {
        std::cout << "  exigirReceita: lancou \"" << e.what() << "\"" << std::endl;
    }

    BancadaCafe bancadaVazia;
    try {
        bancadaVazia.obter(9);
    } catch (const ErroDeAcesso& e) {
        std::cout << "bancada[9]: " << e.what() << " (indice=" << e.indice() << ")" << std::endl;
    }

    std::cout << "vivos=" << MoedorManual::vivos + CoadorV60::vivos << std::endl;
    return 0;
}
