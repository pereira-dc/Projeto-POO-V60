#include "JanelaV60.hpp"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    JanelaV60 janela;
    janela.resize(480, 320);
    janela.show();
    return app.exec();
}
