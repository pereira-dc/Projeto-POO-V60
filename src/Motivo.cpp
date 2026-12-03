#include "v60/Motivo.hpp"

std::string_view descrever(MotivoRecusa motivo) {
    switch (motivo) {
        case MotivoRecusa::CliquesForaDoLimite:
            return "cliques fora do limite do moedor";
        case MotivoRecusa::CafeInsuficiente:
            return "sem cafe para preparar";
        case MotivoRecusa::AguaInsuficiente:
            return "sem agua para preparar";
        case MotivoRecusa::RazaoForaDoComum:
            return "razao agua/cafe fora do comum";
    }
    return "motivo desconhecido";
}
