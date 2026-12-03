#ifndef V60_CONTRATO_HPP
#define V60_CONTRATO_HPP

#include "v60/EquipamentoCafe.hpp"
#include "v60/Calibravel.hpp"
#include "v60/MoedorManual.hpp"
#include "v60/CoadorV60.hpp"
#include "v60/BancadaCafe.hpp"
#include "v60/ContadorDeInstancias.hpp"
#include "v60/Historico.hpp"
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

// Verificacoes estaticas da hierarquia e dos tipos do projeto
static_assert(std::is_abstract_v<EquipamentoCafe>,
              "EquipamentoCafe deve ser abstrata");

static_assert(std::has_virtual_destructor_v<EquipamentoCafe>,
              "EquipamentoCafe precisa de destrutor virtual");

static_assert(!std::is_copy_constructible_v<EquipamentoCafe> &&
              !std::is_copy_assignable_v<EquipamentoCafe>,
              "EquipamentoCafe nao pode ser copiavel");

static_assert(std::is_abstract_v<Calibravel> &&
              sizeof(Calibravel) == sizeof(void*),
              "Calibravel deve ser interface pura sem dados");

static_assert(!std::is_abstract_v<MoedorManual> && std::is_final_v<MoedorManual>,
              "MoedorManual deve ser concreta e final");
static_assert(!std::is_abstract_v<CoadorV60> && std::is_final_v<CoadorV60>,
              "CoadorV60 deve ser concreta e final");

static_assert(std::is_convertible_v<MoedorManual*, EquipamentoCafe*> &&
              std::is_convertible_v<CoadorV60*, EquipamentoCafe*>,
              "As concretas devem converter para EquipamentoCafe*");

static_assert(std::is_base_of_v<EquipamentoCafe, MoedorManual> &&
              std::is_convertible_v<MoedorManual*, EquipamentoCafe*>,
              "MoedorManual deve herdar publicamente de EquipamentoCafe");
static_assert(std::is_base_of_v<Calibravel, MoedorManual> &&
              std::is_convertible_v<MoedorManual*, Calibravel*>,
              "MoedorManual deve herdar publicamente de Calibravel");

using ConteinerBase = std::vector<std::unique_ptr<EquipamentoCafe>>;
static_assert(std::is_base_of_v<ConteinerBase, BancadaCafe>,
              "BancadaCafe deve derivar do vector de unique_ptr");
static_assert(!std::is_convertible_v<BancadaCafe*, ConteinerBase*>,
              "BancadaCafe nao pode converter para o conteiner base");

static_assert(!std::is_convertible_v<Historico<int>, Historico<std::string>> &&
              !std::is_convertible_v<Historico<std::string>, Historico<int>>,
              "Historico<int> e Historico<string> sao tipos distintos");

static_assert(std::is_base_of_v<ContadorDeInstancias<MoedorManual>, MoedorManual> &&
              std::is_base_of_v<ContadorDeInstancias<CoadorV60>, CoadorV60> &&
              !std::is_same_v<ContadorDeInstancias<MoedorManual>, ContadorDeInstancias<CoadorV60>>,
              "Cada classe concreta deve ter seu proprio contador CRTP");

#endif
