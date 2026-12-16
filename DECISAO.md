# Decisões de Projeto

## 1. Por que `EquipamentoCafe` é abstrata?
Porque não existe um "equipamento genérico" na bancada: ou é um moedor (onde faz sentido calcular cliques por grama) ou é um coador (onde o índice é a razão água/café em `ml/g`). Se `tipo()`, `detalheTecnico()` e `calcularIndice()` tivessem implementação padrão, daria para instanciar uma base sem comportamento real. Deixando os três como virtuais puros, o compilador impede instanciar `EquipamentoCafe` diretamente.

## 2. Escolha dos tipos de herança
- **Pública (`MoedorManual` e `CoadorV60` de `EquipamentoCafe`):** relação "é um". Isso permite guardar os dois dentro de um mesmo `std::vector<std::unique_ptr<EquipamentoCafe>>` e imprimir polimorficamente via `operator<<`.
- **Múltipla (`MoedorManual` também de `Calibravel`):** apenas o moedor tem regulagem de cliques. Como `Calibravel` é uma interface pura (sem atributos, só `ajustarCliques` e `lerCliques`), não há problema de estado duplicado.
- **Privada (`BancadaCafe` de `std::vector<std::unique_ptr<EquipamentoCafe>>`):** a bancada usa um vetor internamente, mas não deve expor a interface completa dele (`push_back`, `clear`, `pop_back`), senão código externo poderia inserir `nullptr` ou alterar o vetor sem passar pelas regras da bancada. Só liberei `size`, `empty`, `begin` e `end` com `using`, além de `adicionar` e `obter`.

## 3. Posse e ciclo de vida dos objetos
Os equipamentos são alocados com `std::make_unique` e pertencem exclusivamente ao `std::unique_ptr` dentro do vetor ou da `BancadaCafe`. Quando o bloco no `main` termina, os destrutores rodam automaticamente na ordem inversa e liberam toda a memória. O destrutor virtual em `EquipamentoCafe` garante que a parte derivada (`MoedorManual` / `CoadorV60`) seja destruída corretamente pelo ponteiro da base.

## 4. Sobrecarga de operadores (`<<` e `+=`)
- `operator<<` foi feito como função livre porque o operando da esquerda é `std::ostream`, que não pertence ao projeto. Ele chama `resumoPreparo()`, que por sua vez aciona os métodos virtuais.
- `operator+=` foi feito como método membro de `MoedorManual` porque modifica o estado interno (`cliques`) do próprio objeto à esquerda e retorna `*this`.

## Uso de IA (Unidade II)
Desenvolvi a estrutura das classes e a lógica do domínio V60 por conta própria, mas usei o Gemini pontualmente para tirar dúvidas sobre flags estritas do `CMakeLists.txt` (principalmente `-Wconversion` e `-Wold-style-cast` nas divisões com `double`) e para conferir a sintaxe exata dos `static_assert` com `<type_traits>` no `contrato.hpp`. No final o Claude revisou o projeto e reescreveu o texto do DECISAO em linguagem mais simples.

---

# Unidade III

## 5. Por que `Historico<T>` virou um template?
Na bancada eu precisava guardar tanto o histórico de regulagens do moedor (`int`) quanto o histórico de grãos usados nas extrações (`std::string`), sempre descartando o registro mais antigo quando atinge o limite. Como a lógica de fila limitada é idêntica, transformar `Historico` em template evita duplicar a classe e permite reutilizar para outros tipos no futuro.

## 6. Restrições de tipo no `Historico<T>` (`static_assert`)
- **`!std::is_pointer_v<T>`:** o histórico armazena cópias dos valores. Se aceitasse ponteiros brutos (como `EquipamentoCafe*` ou `int*`), poderia guardar um endereço que já foi liberado pelo `unique_ptr` em outro escopo.
- **`std::is_copy_constructible_v<T>`:** `registrar` e `ultimo` trabalham por cópia. Tipos de posse exclusiva como `std::unique_ptr` não podem ser copiados e gerariam erros confusos dentro do `std::vector` se não fossem barrados logo na entrada do template.

## 7. Estratégia de tratamento de erros (`optional`, `variant` e exceções)
- **`std::optional<T>` em `Historico::ultimo()`:** consultar o último item de um histórico vazio não é uma falha de execução, apenas ausência de dado. Retornar `std::nullopt` deixa o chamador tratar isso com um simples `if`.
- **`std::variant<Receita, MotivoRecusa>` em `interpretarReceita`:** ao validar parâmetros de extração, quem chama quer saber exatamente qual regra falhou (cliques, massa de café, água ou proporção) para ajustar a receita.
- **Exceções (`ErroDeConteudo` e `ErroDeAcesso`):** usadas quando a função promete entregar um objeto pronto e não há como continuar sem ele (`exigirReceita` e `BancadaCafe::obter`). `exigirReceita` reaproveita `interpretarReceita` para manter a regra de validação centralizada.

## 8. Por que `ContadorDeInstancias<T>` não tem destrutor virtual e usa construtor protegido?
Com CRTP (`class MoedorManual : public ContadorDeInstancias<MoedorManual>`), cada classe concreta herda de uma especialização diferente e ganha seus próprios contadores estáticos (`vivos` e `criados`). Como ninguém manipula objetos via ponteiro `ContadorDeInstancias<T>*` para deletá-los, não faz sentido colocar destrutor virtual (evita `vtable` desnecessária). O construtor e o destrutor ficam `protected` para impedir que alguém instancie `ContadorDeInstancias<MoedorManual>` avulso fora da herança.

## O que o compilador disse

**Quebra 1: `Historico<int*>` no `main`** (disparou o primeiro `static_assert`, o do ponteiro)
```text
In file included from include/v60/contrato.hpp:10,
                 from src/main.cpp:1:
include/v60/Historico.hpp: In instantiation of 'class Historico<int*>':
src/main.cpp:65:33:   required from here
include/v60/Historico.hpp:14:25: error: static assertion failed: Historico guarda copias dos valores, nao ponteiros
   14 |     static_assert(!std::is_pointer_v<T>,
      |                    ~~~~~^~~~~~~~~~~~~~~
include/v60/Historico.hpp:14:25: note: '!(bool)std::is_pointer_v<int*>' evaluates to false
```

**Quebra 2: `if constexpr` trocado por `if`** (o ramo dos números não vale pra `string`, e o ramo do texto não vale pra `int`)
```text
In file included from include/v60/contrato.hpp:10,
                 from src/main.cpp:1:
include/v60/Historico.hpp: In instantiation of 'std::string Historico<T>::resumo() const [with T = int; std::string = std::__cxx11::basic_string<char>]':
src/main.cpp:70:90:   required from here
include/v60/Historico.hpp:60:23: error: request for member 'empty' in 'v', which is of non-class type 'const int'
   60 |                 if (v.empty()) {
      |                     ~~^~~~~
include/v60/Historico.hpp: In instantiation of 'std::string Historico<T>::resumo() const [with T = std::__cxx11::basic_string<char>; std::string = std::__cxx11::basic_string<char>]':
src/main.cpp:73:91:   required from here
include/v60/Historico.hpp:53:25: error: invalid 'static_cast' from type 'const std::__cxx11::basic_string<char>' to type 'double'
   53 |                 soma += static_cast<double>(v);
      |                         ^~~~~~~~~~~~~~~~~~~~~~
```

**Quebra 3: valor novo no `MotivoRecusa` sem tratar no `switch`** (acrescentei `TemperaturaInvalida`)
```text
src/Motivo.cpp: In function 'std::string_view descrever(MotivoRecusa)':
src/Motivo.cpp:4:12: error: enumeration value 'TemperaturaInvalida' not handled in switch [-Werror=switch]
    4 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```
As três quebras foram desfeitas, o código no repositório é o certo.

## Uso de IA (Unidade III)
Usei o Claude pra montar o código da Unidade III (template, CRTP, erros e o `main`), gerar as mensagens das três quebras (acima, com o g++ 13.3) e rascunhar as respostas. Depois li e fiz ajustes no código e nos textos.

O que o Claude errou, e como foi corrigido depois de analisar:

1. **Projeto errado como base.** Montou a primeira versão da Unidade III em cima do projeto original e não da versão que eu já tinha. Isso apagaria as minhas respostas da Unidade II do DECISAO. Eu percebi comparando os arquivos, e ele refez tudo em cima da versão certa.
2. **Teste das quebras 2 e 3 que não quebrou nada.** Na primeira tentativa o compilador não deu erro nenhum, e o certo era dar. A pasta com o código quebrado vinha depois da pasta original na linha do `g++`, então ele lia os arquivos originais, sem a quebra. Concluiu que o problema era o teste e não o código, arrumou a ordem das pastas e só aí saíram as mensagens que estão acima.
3. **Linha de saída confusa no `main`.** Aparecia `ultimo=Sidamo, Bourbon, Geisha, Sidamo`, que parecia ter quatro grãos. Era o último e o resumo juntos. Trocou a vírgula por ` | ` pra separar.
4. **Script de commits incompleto.** Ao simular os commits num repositório de teste, o `git status` mostrou que o `.gitignore` e o `EquipamentoCafe.cpp` que eu tinha alterado ficariam de fora de todos os commits. Acrescentou os dois no primeiro commit.

---

# Unidade III: o segundo front-end

## 9. O que mudou de lugar no seu código para que a GUI fosse possível?
O texto da resposta da receita. Estava dentro do `mostrarResposta` do `main` do terminal, que montava a frase "serve (...)" ou "recusada, ...". Isso não era do terminal, então foi pra `textoDaResposta` no núcleo, e agora o terminal e a janela usam a mesma função. O `main` do terminal foi pra `src/terminal/` e ganhou o `ApresentadorTerminal`, que cumpre o contrato `Apresentador` do núcleo.

## 10. Como se liga e desliga a GUI?
A opção se chama `V60_GUI`. Ligada: `cmake -B build -DV60_GUI=ON` (é o padrão, e o `make` usa). Desligada: `cmake -B build -DV60_GUI=OFF` (o `make verifica` usa). Com ela desligada o `find_package(Qt6 ...)`, o `AUTOMOC` e o alvo `v60_gui` ficam dentro do `if`, então o Qt nem é procurado.

## 11. O `new` do Qt contradiz o que você aprendeu sobre posse?
Não. São duas regras de posse. No núcleo, o `unique_ptr` é dono dos equipamentos e o `Historico` é dono dos dados. Na janela, cada widget criado com `new` recebe a janela como pai, e a janela é quem destrói. A fronteira é o `atualizarLista`: ele só copia o texto do `Historico` pra `QString` e pra lista, sem passar posse nenhuma.

## 12. Por que o Qt proíbe duas bases QObject em vez de usar herança virtual?
Porque o QObject tem identidade: nome, pai, filhos e conexões. Com duas cópias, um objeto teria dois pais e dois conjuntos de conexões, e o botão deixaria de ser "este botão". Herança virtual juntaria as cópias, mas o Qt prefere proibir a deixar o objeto sem uma identidade só.

## O que o compilador disse

**Quebra 1: `CMAKE_AUTOMOC` desligado** (erro na ligação, não na compilação)
```text
main.cpp:(.text._ZN9JanelaV60D2Ev[_ZN9JanelaV60D5Ev]+0x13): undefined reference to `vtable for JanelaV60'
/usr/bin/ld: main.cpp:(.text._ZN9JanelaV60D2Ev[_ZN9JanelaV60D5Ev]+0x25): undefined reference to `vtable for JanelaV60'
/usr/bin/ld: main.cpp:(.text._ZN9JanelaV60D2Ev[_ZN9JanelaV60D5Ev]+0x3b): undefined reference to `vtable for JanelaV60'
JanelaV60.cpp:(.text+0x64): undefined reference to `vtable for JanelaV60'
/usr/bin/ld: JanelaV60.cpp:(.text+0x76): undefined reference to `vtable for JanelaV60'
/usr/bin/ld: CMakeFiles/v60_gui.dir/src/gui/JanelaV60.cpp.o:JanelaV60.cpp:(.text+0x8c): more undefined references to `vtable for JanelaV60' follow
```

**Quebra 2: `Apresentador` antes de `QWidget` na `JanelaV60`**
```text
build/v60_gui_autogen/MXUWEOXILK/moc_JanelaV60.cpp:77:48: error: 'staticMetaObject' is not a member of 'Apresentador'
   77 |     QMetaObject::SuperData::link<Apresentador::staticMetaObject>(),
build/v60_gui_autogen/MXUWEOXILK/moc_JanelaV60.cpp:77:65: error: no matching function for call to 'QMetaObject::SuperData::link<<expression error> >()'
   77 |     QMetaObject::SuperData::link<Apresentador::staticMetaObject>(),
/usr/include/x86_64-linux-gnu/qt6/QtCore/qobjectdefs.h:391:69: note: candidate: 'template<const QMetaObject& MO> static constexpr QMetaObject::SuperData QMetaObject::SuperData::link()'
/usr/include/x86_64-linux-gnu/qt6/QtCore/qobjectdefs.h:391:69: note:   template argument deduction/substitution failed:
build/v60_gui_autogen/MXUWEOXILK/moc_JanelaV60.cpp:77:65: error: template argument 1 is invalid
   77 |     QMetaObject::SuperData::link<Apresentador::staticMetaObject>(),
```

**Quebra 3: classe `Duplo` derivando de `QWidget` e `QLabel`** (a primeira linha é do moc, as outras são do compilador)
```text
AutoMoc: src/gui/Duplo.hpp:7:1: warning: Class Duplo inherits from two QObject subclasses QWidget and QLabel. This is not supported!
In file included from build/v60_gui_autogen/MXUWEOXILK/moc_Duplo.cpp:10,
build/v60_gui_autogen/MXUWEOXILK/../../../src/gui/Duplo.hpp:5:7: error: direct base 'QWidget' inaccessible in 'Duplo' due to ambiguity [-Werror=inaccessible-base]
    5 | class Duplo : public QWidget, public QLabel {
build/v60_gui_autogen/MXUWEOXILK/moc_Duplo.cpp: In member function 'virtual const QMetaObject* Duplo::metaObject() const':
build/v60_gui_autogen/MXUWEOXILK/moc_Duplo.cpp:83:21: error: 'QObject' is an ambiguous base of 'Duplo'
build/v60_gui_autogen/MXUWEOXILK/moc_Duplo.cpp:83:50: error: 'QObject' is an ambiguous base of 'Duplo'
build/v60_gui_autogen/MXUWEOXILK/moc_Duplo.cpp: In member function 'virtual void* Duplo::qt_metacast(const char*)':
```
As três quebras foram desfeitas, o código no repositório é o certo.

## Uso de IA (Unidade III, segundo front-end)
Usei o Claude pra montar o código do terminal separado, da janela Qt e do CMake, e pra gerar as três mensagens (g++ 13.3, Qt 6.4.2). Depois li e ajustei.

O que o Claude errou, e como foi corrigido: o primeiro script que mexia no `main` do terminal procurava um comentário que eu já tinha apagado e parou no meio. Ao conferir o build, ele viu que o `main` ainda tinha o código antigo, refez a edição e comparou a saída do terminal com a de antes, que ficou igual.
