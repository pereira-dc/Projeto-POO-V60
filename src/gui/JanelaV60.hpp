#ifndef V60_JANELAV60_HPP
#define V60_JANELAV60_HPP

#include "v60/Apresentador.hpp"
#include "v60/Historico.hpp"
#include <QWidget>
#include <string>

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

// a janela e um QWidget (primeiro, o moc exige) e tambem um Apresentador do dominio
class JanelaV60 : public QWidget, public Apresentador {
    Q_OBJECT

public:
    explicit JanelaV60(QWidget* pai = nullptr);

    void mostrarMensagem(const std::string& texto) override;

private slots:
    void interpretar();
    void exigir();

private:
    bool lerCliques(int& cliques);
    void atualizarLista();

    static constexpr double GRAMAS = 15.0;
    static constexpr double AGUA_ML = 250.0;

    Historico<std::string> receitas;   // o nucleo e dono dos dados
    QLineEdit* campoCliques;
    QPushButton* botaoInterpretar;
    QPushButton* botaoExigir;
    QLabel* status;
    QListWidget* lista;                // so reflete o historico
};

#endif
