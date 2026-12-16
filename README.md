# Bancada de Café Coado (V60)

Projeto em C++17 que modela equipamentos e receitas de extração no método Hario V60, dando sequência ao domínio da Unidade I. O foco é organizar a hierarquia de equipamentos da bancada, gerenciar memória automaticamente com `std::unique_ptr`, validar contratos em tempo de compilação e tratar erros de domínio e de histórico genérico.

## Como compilar e rodar

```bash
make
make roda
make verifica
make limpa
```

## Estrutura do código

| Arquivo / Classe | O que faz | Observação |
| :--- | :--- | :--- |
| `EquipamentoCafe` | Classe base com `resumoPreparo()` e métodos virtuais puros (`tipo`, `detalheTecnico`, `calcularIndice`). | Base abstrata, não copiável e com destrutor virtual |
| `Calibravel` | Interface pura para equipamentos com ajuste de granulometria em cliques. | Apenas métodos virtuais puros |
| `MoedorManual` | Modela um moedor manual (ex.: Timemore C3), limita cliques entre 0 e 300 e calcula cliques/grama. | `final`, herança pública de `EquipamentoCafe` e `Calibravel` |
| `CoadorV60` | Modela o preparo no V60 com grão e volume de água, calculando a proporção `ml/g`. | `final`, herança pública de `EquipamentoCafe` |
| `BancadaCafe` | Guarda os equipamentos montados na bancada via `std::unique_ptr`. | Herança privada de `std::vector` para bloquear inserção de nulos |
| `Historico<T>` | Armazena os últimos registros (cliques ou nomes de grãos) com limite fixo. | Template de classe em `Historico.hpp` com `if constexpr` e `std::optional` |
| `ContadorDeInstancias<T>` | Contabiliza instâncias `vivos` e `criados` separadamente por tipo concreto. | Base CRTP com construtor e destrutor protegidos |
| `Erros.hpp` | Hierarquia `ErroCafe` -> `ErroDeConteudo` e `ErroDeAcesso`. | Derivam de `std::runtime_error` |
| `Apresentador` | Contrato de quem mostra mensagens. O terminal e a janela cumprem. | Interface pura |
| `JanelaV60` | Janela Qt com campo, dois botões, status e lista. | `QWidget` primeiro, depois `Apresentador` |
| `Receita.hpp` / `Motivo.hpp` | `interpretarReceita` (retorna `std::variant`) e `exigirReceita` (lança `ErroDeConteudo`). | Compartilham a mesma regra de validação |

## Compilar e rodar (terminal e janela)

```bash
make               # constroi v60_terminal e v60_gui
make roda          # demonstracao do terminal
make gui           # abre a janela Qt
make verifica      # portao sem Qt (cmake -DV60_GUI=OFF)
make verifica-gui  # portao com a janela ligada
```
Precisa do Qt 6 so para a janela: `sudo apt install qt6-base-dev`.

## Exemplo de saída (`make roda`)

```text
=== 1. o acervo polimorfico ===
[Moedor] Timemore C3 | cafe: 15.0g | regulagem: 90 cliques | indice: 6.00
[Coador V60] Hario V60 02 | cafe: 15.0g | grao: Bourbon, agua: 250ml | indice: 16.67
[Coador V60] Hario V60 01 | cafe: 16.0g | grao: Geisha, agua: 240ml | indice: 15.00
=== 2. os operadores ===
antes: [Moedor] Timemore C3 | cafe: 15.0g | regulagem: 100 cliques | indice: 6.67
depois (+= 20): [Moedor] Timemore C3 | cafe: 15.0g | regulagem: 120 cliques | indice: 8.00
bancada[0]: [Coador V60] V60 Ceramica | cafe: 15.0g | grao: Sidamo, agua: 250ml | indice: 16.67
=== 3. os contadores ===
dentro do escopo:
vivos=5 criados=5
depois do escopo:
vivos=0
=== 4. os templates ===
Historico<int>: ultimo=150 | media 130.0
Historico<string>: ultimo=Sidamo | Bourbon, Geisha, Sidamo
Moedor: vivos=1 criados=3
Coador: vivos=2 criados=5
=== 5. os erros ===
receita boa: serve (15g, 250ml, 90 cliques)
receita com 350 cliques: recusada, cliques fora do limite do moedor
receita com 0g de cafe: recusada, sem cafe para preparar
receita com 500ml de agua: recusada, razao agua/cafe fora do comum
historico vazio: sem ultimo (nullopt)
a mesma entrada (350 cliques) nas duas funcoes:
  interpretarReceita: recusada, cliques fora do limite do moedor
  exigirReceita: lancou "receita recusada: cliques fora do limite do moedor"
bancada[9]: nao existe equipamento na posicao 9 (indice=9)
vivos=0
```
