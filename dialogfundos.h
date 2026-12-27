#ifndef DIALOGFUNDOS_H
#define DIALOGFUNDOS_H

#include <QDialog>
#include "fundos.h"

namespace Ui {
class DialogFundos;
}

class DialogFundos : public QDialog
{
    Q_OBJECT

public:
    explicit DialogFundos(QWidget *parent = nullptr);
    ~DialogFundos();

    Fundos* CriarFundo(size_t Id);
    void Preencher(Fundos* F); //usado para editar

public slots:
    void accept() override; //chamado pelo OK

private slots:
    void AoMudarTipo(int Tipo);

private:
    Ui::DialogFundos *ui;
};

#endif // DIALOGFUNDOS_H
