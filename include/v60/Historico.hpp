#ifndef V60_HISTORICO_HPP
#define V60_HISTORICO_HPP

#include <cstddef>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

template <typename T>
class Historico {
    static_assert(!std::is_pointer_v<T>,
                  "Historico guarda copias dos valores, nao ponteiros");
    static_assert(std::is_copy_constructible_v<T>,
                  "O tipo T do Historico precisa ser copiavel");

private:
    std::vector<T> itens;
    std::size_t maximo;

public:
    explicit Historico(std::size_t tamanhoMaximo) : maximo(tamanhoMaximo) {}

    void registrar(const T& valor) {
        if (maximo == 0) {
            return;
        }
        if (itens.size() == maximo) {
            itens.erase(itens.begin());
        }
        itens.push_back(valor);
    }

    std::size_t tamanho() const { return itens.size(); }

    // para quem precisa mostrar o historico (a janela le daqui)
    const std::vector<T>& todos() const { return itens; }

    std::optional<T> ultimo() const {
        if (itens.empty()) {
            return std::nullopt;
        }
        return itens.back();
    }

    std::string resumo() const {
        if (itens.empty()) {
            return "vazio";
        }
        std::ostringstream oss;
        if constexpr (std::is_arithmetic_v<T>) {
            double soma = 0.0;
            for (const T& v : itens) {
                soma += static_cast<double>(v);
            }
            oss << "media " << std::fixed << std::setprecision(1)
                << soma / static_cast<double>(itens.size());
        } else {
            bool primeiro = true;
            for (const T& v : itens) {
                if (v.empty()) {
                    continue;
                }
                if (!primeiro) {
                    oss << ", ";
                }
                oss << v;
                primeiro = false;
            }
        }
        return oss.str();
    }
};

#endif
