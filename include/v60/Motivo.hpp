#ifndef V60_MOTIVO_HPP
#define V60_MOTIVO_HPP

#include <string_view>

enum class MotivoRecusa {
    CliquesForaDoLimite,
    CafeInsuficiente,
    AguaInsuficiente,
    RazaoForaDoComum
};

std::string_view descrever(MotivoRecusa motivo);

#endif
