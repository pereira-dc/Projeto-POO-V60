#include "v60/BancadaCafe.hpp"
#include <utility>

void BancadaCafe::adicionar(std::unique_ptr<EquipamentoCafe> item) {
    if (item) {
        Base::push_back(std::move(item));
    }
}

const EquipamentoCafe& BancadaCafe::obter(std::size_t idx) const {
    return *Base::at(idx);
}
