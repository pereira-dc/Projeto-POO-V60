#include "v60/BancadaCafe.hpp"
#include "v60/Erros.hpp"
#include <utility>

void BancadaCafe::adicionar(std::unique_ptr<EquipamentoCafe> item) {
    if (item) {
        Base::push_back(std::move(item));
    }
}

const EquipamentoCafe& BancadaCafe::obter(std::size_t idx) const {
    if (idx >= Base::size()) {
        throw ErroDeAcesso(idx);
    }
    return *Base::operator[](idx);
}
