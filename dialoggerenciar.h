#ifndef DIALOGGERENCIAR_H
#define DIALOGGERENCIAR_H

#include <QDialog>
#include "pessoa.h"

class QTableWidget;

namespace Ui {
class DialogGerenciar;
}

class DialogGerenciar : public QDialog
{
    Q_OBJECT

public:
    explicit DialogGerenciar(Pessoa* P, QWidget *parent = nullptr);
    ~DialogGerenciar();

private slots:
    void Editar();
    void Excluir();

private:
    Ui::DialogGerenciar *ui;
    Pessoa* m_Pessoa; //nao e dono, quem deleta e a MainWindow

    void PreencherTabelas();
    QTableWidget* TabelaAtual();
    int LinhaSelecionada(); //-1 se nada estiver selecionado
};

#endif // DIALOGGERENCIAR_H
