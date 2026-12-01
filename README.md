# Sistema de Preparo de Café Coado (V60)

DAVI CAVALCANTE PEREIRA - 20250018673

Este projeto modela uma bancada simples de preparo de café filtrado no método V60, dando continuidade ao domínio da Unidade I. O sistema representa equipamentos que participam da extração, como o moedor manual regulável por cliques e o coador V60 que combina massa de grão e volume de água para calcular a proporção de preparo.

A organização separa os cabeçalhos da implementação e utiliza polimorfismo para tratar diferentes equipamentos da bancada de forma uniforme, garantindo gerenciamento automático de memória e verificação estática das relações entre classes em tempo de compilação.

## Como compilar e rodar

```bash
make
make roda
make verifica
make limpa
```

## Classes do sistema

| Classe | Papel no domínio | Forma de herança |
| :--- | :--- | :--- |
| `EquipamentoCafe` | Base comum para equipamentos da bancada, definindo o formato do resumo de preparo e exigindo cálculo de índice técnico. | Base abstrata (`R5`) |
| `Calibravel` | Contrato para equipamentos que permitem ajuste fino de granulometria em cliques. | Interface pura (`R6`) |
| `MoedorManual` | Representa o moedor manual (ex.: Timemore C3), controlando cliques entre 0 e 300 e calculando cliques por grama. | Concreta `final` com herança pública dupla: `EquipamentoCafe` e `Calibravel` (`R7`, `R8`) |
| `CoadorV60` | Representa o preparo no V60 com um grão específico, calculando a razão água/café (`ml/g`). | Concreta `final` com herança pública de `EquipamentoCafe` (`R7`) |
| `BancadaCafe` | Coleção organizada de equipamentos montados na bancada de extração. | Herança `private` de `std::vector<std::unique_ptr<EquipamentoCafe>>` (`R9`) |

## Saída de `make roda`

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
```
