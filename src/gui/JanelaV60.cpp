#include "JanelaV60.hpp"
#include "v60/Erros.hpp"
#include "v60/Receita.hpp"
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <variant>

JanelaV60::JanelaV60(QWidget* pai)
    : QWidget(pai), receitas(5) {
    setWindowTitle("Bancada V60");

    campoCliques = new QLineEdit(this);
    campoCliques->setPlaceholderText("cliques do moedor (0 a 300)");
    botaoInterpretar = new QPushButton("Interpretar", this);
    botaoExigir = new QPushButton("Exigir", this);
    status = new QLabel("digite os cliques para a receita de 15g e 250ml", this);
    lista = new QListWidget(this);

    auto* linha = new QHBoxLayout();
    linha->addWidget(campoCliques);
    linha->addWidget(botaoInterpretar);
    linha->addWidget(botaoExigir);

    auto* principal = new QVBoxLayout(this);
    principal->addLayout(linha);
    principal->addWidget(status);
    principal->addWidget(lista);

    connect(botaoInterpretar, &QPushButton::clicked, this, &JanelaV60::interpretar);
    connect(botaoExigir, &QPushButton::clicked, this, &JanelaV60::exigir);
}

void JanelaV60::mostrarMensagem(const std::string& texto) {
    status->setText(QString::fromStdString(texto));
}

bool JanelaV60::lerCliques(int& cliques) {
    bool ok = false;
    cliques = campoCliques->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Entrada invalida", "digite um numero inteiro de cliques");
    }
    return ok;
}

// o variant vira texto no status (a mesma funcao do terminal)
void JanelaV60::interpretar() {
    int cliques = 0;
    if (!lerCliques(cliques)) {
        return;
    }
    auto resposta = interpretarReceita(GRAMAS, AGUA_ML, cliques);
    mostrarMensagem(textoDaResposta(resposta));
    if (std::holds_alternative<Receita>(resposta)) {
        receitas.registrar(textoDaResposta(resposta));
        atualizarLista();
    }
}

// a excecao vira QMessageBox
void JanelaV60::exigir() {
    int cliques = 0;
    if (!lerCliques(cliques)) {
        return;
    }
    try {
        Receita r = exigirReceita(GRAMAS, AGUA_ML, cliques);
        mostrarMensagem(textoDaResposta(r));
        receitas.registrar(textoDaResposta(r));
        atualizarLista();
    } catch (const ErroDeConteudo& e) {
        QMessageBox::critical(this, "Receita recusada",
                              QString::fromUtf8(e.what()));
    }
}

// a lista e um reflexo do Historico
void JanelaV60::atualizarLista() {
    lista->clear();
    for (const std::string& item : receitas.todos()) {
        lista->addItem(QString::fromStdString(item));
    }
}
