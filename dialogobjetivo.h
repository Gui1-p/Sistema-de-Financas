#ifndef DIALOGOBJETIVO_H
#define DIALOGOBJETIVO_H

#include <QDialog>
#include "objetivo.h"

namespace Ui {
class DialogObjetivo;
}

class DialogObjetivo : public QDialog
{
    Q_OBJECT

public:
    explicit DialogObjetivo(QWidget *parent = nullptr);
    ~DialogObjetivo();

    Objetivo CriarObjetivo();
    void Preencher(Objetivo& O); //usado para editar

public slots:
    void accept() override; //chamado pelo OK

private:
    Ui::DialogObjetivo *ui;
};

#endif // DIALOGOBJETIVO_H
