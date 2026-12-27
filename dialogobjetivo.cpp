#include "dialogobjetivo.h"
#include "ui_dialogobjetivo.h"
#include <QMessageBox>

DialogObjetivo::DialogObjetivo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogObjetivo)
{
    ui->setupUi(this);
    ui->Data->setDate(QDate::currentDate());
}

DialogObjetivo::~DialogObjetivo()
{
    delete ui;
}

Objetivo DialogObjetivo::CriarObjetivo()
{
    QDate d = ui->Data->date();
    return Objetivo(
        ui->Nome->text().toStdString(),
        Data(d.day(), d.month(), d.year()),
        ui->Descricao->toPlainText().toStdString(),
        ui->ValorAlvo->value(),
        ui->ValorAtual->value()
    );
}

void DialogObjetivo::Preencher(Objetivo& O)
{
    setWindowTitle("Editar Objetivo");
    ui->label_2->setText("Editar Objetivo");

    Data d = O.GetDataLimite();
    ui->Nome->setText(QString::fromStdString(O.GetNome()));
    ui->Descricao->setPlainText(QString::fromStdString(O.GetDetalhes()));
    ui->Data->setDate(QDate(d.GetAno(), d.GetMes(), d.GetDia()));
    ui->ValorAlvo->setValue(O.GetValorAlvo());
    ui->ValorAtual->setValue(O.GetValorAtual());
}

//so fecha o dialog se os campos estiverem certos
void DialogObjetivo::accept()
{
    if (ui->Nome->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Objetivo", "Preencha o nome.");
        return;
    }
    if (ui->ValorAlvo->value() <= 0) {
        QMessageBox::warning(this, "Objetivo", "O valor alvo precisa ser maior que zero.");
        return;
    }
    QDialog::accept();
}
