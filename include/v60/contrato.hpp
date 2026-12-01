#ifndef V60_CONTRATO_HPP
#define V60_CONTRATO_HPP

#include "v60/EquipamentoCafe.hpp"
#include "v60/Calibravel.hpp"
#include "v60/MoedorManual.hpp"
#include "v60/CoadorV60.hpp"
#include "v60/BancadaCafe.hpp"
#include <memory>
#include <type_traits>
#include <vector>

// a) A base e abstrata (R5)
static_assert(std::is_abstract_v<EquipamentoCafe>,
              "EquipamentoCafe deve ser uma classe base abstrata");

// b) A base tem destrutor virtual (R5)
static_assert(std::has_virtual_destructor_v<EquipamentoCafe>,
              "EquipamentoCafe deve ter destrutor virtual");

// c) A base nao e copiavel (R5)
static_assert(!std::is_copy_constructible_v<EquipamentoCafe> &&
              !std::is_copy_assignable_v<EquipamentoCafe>,
              "EquipamentoCafe nao pode ser copiavel");

// d) A interface pura nao tem dado algum (R6)
static_assert(std::is_abstract_v<Calibravel> &&
              sizeof(Calibravel) == sizeof(void*),
              "Calibravel deve ser interface pura sem atributos");

// e) As concretas nao sao abstratas e sao final (R7)
static_assert(!std::is_abstract_v<MoedorManual> && std::is_final_v<MoedorManual>,
              "MoedorManual deve ser concreta e final");
static_assert(!std::is_abstract_v<CoadorV60> && std::is_final_v<CoadorV60>,
              "CoadorV60 deve ser concreta e final");

// f) As concretas convertem para a base - heranca publica (R7)
static_assert(std::is_convertible_v<MoedorManual*, EquipamentoCafe*> &&
              std::is_convertible_v<CoadorV60*, EquipamentoCafe*>,
              "Concretas devem converter para EquipamentoCafe* (heranca publica)");

// g) Classe de heranca multipla deriva das duas bases publicamente (R8)
static_assert(std::is_base_of_v<EquipamentoCafe, MoedorManual> &&
              std::is_convertible_v<MoedorManual*, EquipamentoCafe*>,
              "MoedorManual deve herdar publicamente de EquipamentoCafe");
static_assert(std::is_base_of_v<Calibravel, MoedorManual> &&
              std::is_convertible_v<MoedorManual*, Calibravel*>,
              "MoedorManual deve herdar publicamente de Calibravel");

// h) BancadaCafe deriva do conteiner, mas nao converte para ele (R9)
using ConteinerBase = std::vector<std::unique_ptr<EquipamentoCafe>>;
static_assert(std::is_base_of_v<ConteinerBase, BancadaCafe>,
              "BancadaCafe deve derivar de std::vector<std::unique_ptr<EquipamentoCafe>>");
static_assert(!std::is_convertible_v<BancadaCafe*, ConteinerBase*>,
              "BancadaCafe deve usar heranca privada (nao pode converter para o conteiner)");

#endif
