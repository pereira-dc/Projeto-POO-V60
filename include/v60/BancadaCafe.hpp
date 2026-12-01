#ifndef V60_BANCADACAFE_HPP
#define V60_BANCADACAFE_HPP

#include "v60/EquipamentoCafe.hpp"
#include <memory>
#include <vector>

class BancadaCafe : private std::vector<std::unique_ptr<EquipamentoCafe>> {
private:
    using Base = std::vector<std::unique_ptr<EquipamentoCafe>>;

public:
    using Base::size;
    using Base::empty;
    using Base::begin;
    using Base::end;

    void adicionar(std::unique_ptr<EquipamentoCafe> item);
    const EquipamentoCafe& obter(std::size_t idx) const;
};

#endif
