# Decisões do projeto

## 1. Por que a base é abstrata?
Porque um "equipamento de café" qualquer não existe de verdade na bancada. Não dá pra saber o que mostrar nem que número calcular sem saber se é o moedor (cliques por grama) ou o coador (água por café). Se eu desse um corpo padrão pra essas funções, dava pra criar um equipamento sem tipo, que mostraria um número sem sentido.

## 2. Por que cada herança é da forma que é?
- **Pública** (`MoedorManual` e `CoadorV60` de `EquipamentoCafe`): os dois *são* equipamentos da bancada, então posso guardar tudo junto e tratar pelo ponteiro da base.
- **Múltipla** (`MoedorManual` também de `Calibravel`): o moedor é equipamento e *cumpre* o contrato de ajustar cliques. O coador não tem regulagem, então não herda isso.
- **Privada** (`BancadaCafe` de `std::vector<...>`): a bancada é *feita com* um vetor, mas não *é* um vetor. Não expus `push_back`, `pop_back`, `clear` e `erase`, porque ninguém de fora deve poder colocar ponteiro nulo ou tirar equipamento da bancada de qualquer jeito. Só deixei `size`, `empty`, `begin` e `end`, e o `adicionar` que recusa nulo.

## 3. Quem é dono de quê?
Cada equipamento é criado com `std::make_unique` e fica dentro de um `unique_ptr`, que é o único dono. Quando o vetor ou a bancada sai do escopo no `main`, o destrutor virtual roda e libera cada um. O contador `vivos` voltar a zero mostra isso.

## 4. Por que cada operador é membro ou livre?
O `operator<<` é livre porque o lado esquerdo é o `std::cout`, que não é minha classe e eu não posso mexer nele. O `operator+=` é membro do `MoedorManual` porque o lado esquerdo é o próprio moedor, que é quem tem os cliques que mudam. Ele devolve `*this`.

## Uso de IA
Usei o Gemini pra ter ideias de como encaixar o tema do V60 nos requisitos e pra me ajudar com erros de compilação (as flags como `-Wconversion` e os `static_assert` do `contrato.hpp`). No final usei o Claude pra revisar o projeto e deixar o texto mais simples. A IA às vezes mudou nome de arquivo e de classe no meio do caminho, e eu tive que acertar pra tudo bater de novo.
