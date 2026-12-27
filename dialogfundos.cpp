#include "dialogfundos.h"
#include "ui_dialogfundos.h"
#include <QMessageBox>

DialogFundos::DialogFundos(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogFundos)
{
    ui->setupUi(this);
    setMinimumWidth(400); //para nao encolher quando os campos mudam

    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    ui->TipoFundo->addItems({"Poupanca", "Investimento", "Cartao de credito"});
    QDate hoje = QDate::currentDate();
    ui->Data_2->setDate(hoje);
    ui->Termino->setDate(hoje.addYears(1));
    ui->Fechamento->setDate(hoje.addDays(5));
    ui->Vencimento->setDate(hoje.addDays(15));

    connect(ui->TipoFundo, &QComboBox::currentIndexChanged, this, &DialogFundos::AoMudarTipo);
    AoMudarTipo(0);
}

DialogFundos::~DialogFundos()
{
    delete ui;
}

//converte a data da tela para a nossa classe Data
static Data ParaData(QDate d) {return Data(d.day(), d.month(), d.year());}
static QDate ParaQDate(Data d) {return QDate(d.GetAno(), d.GetMes(), d.GetDia());}

//mostra so os campos do tipo escolhido: 0 poupanca, 1 investimento, 2 cartao
void DialogFundos::AoMudarTipo(int Tipo)
{
    ui->frame_10->setVisible(Tipo != 2); //rentabilidade
    ui->frame_5->setVisible(Tipo != 2);  //valor aplicado
    ui->frame_8->setVisible(Tipo == 2);  //limite
    ui->FrameTermino->setVisible(Tipo == 1);
    ui->FrameFechamento->setVisible(Tipo == 2);
    ui->FrameVencimento->setVisible(Tipo == 2);
    adjustSize();
}

Fundos* DialogFundos::CriarFundo(size_t Id)
{
    Data abertura = ParaData(ui->Data_2->date());
    string nome = ui->Nome_2->text().toStdString();
    double valor = ui->ValorAtual_2->value();
    float rent = (float) ui->Rentabilidade->value();

    switch (ui->TipoFundo->currentIndex()) {
    case 0:
        return new Poupanca(nome, abertura, valor, rent, Id);

    case 1:
        return new Investimento(nome, abertura, valor, rent, ParaData(ui->Termino->date()), Id);

    default:
        return new CartaoCredito(nome, abertura, 0.0,
            ParaData(ui->Fechamento->date()),
            ParaData(ui->Vencimento->date()),
            Id, ui->Limite->value());
    }
}

void DialogFundos::Preencher(Fundos* F)
{
    setWindowTitle("Editar Fundo");
    ui->label_3->setText("Editar Fundo");

    ui->Nome_2->setText(QString::fromStdString(F->GetNome()));
    ui->Data_2->setDate(ParaQDate(F->GetAbertura()));
    ui->ValorAtual_2->setValue(F->GetValorAplicado());

    if (F->Tipo() == "CartaoCredito") {
        CartaoCredito* c = (CartaoCredito*) F;
        ui->TipoFundo->setCurrentIndex(2);
        ui->Fechamento->setDate(ParaQDate(c->GetFechamento()));
        ui->Vencimento->setDate(ParaQDate(c->GetVencimento()));
        ui->Limite->setValue(c->GetLimite());
    }
    else {
        Poupanca* p = (Poupanca*) F; //investimento tambem e uma poupanca
        ui->TipoFundo->setCurrentIndex(0);
        ui->Rentabilidade->setValue(p->GetRentabilidade());

        if (F->Tipo() == "Investimento") {
            ui->TipoFundo->setCurrentIndex(1);
            ui->Termino->setDate(ParaQDate(((Investimento*) F)->GetTermino()));
        }
    }
}

//so fecha o dialog se os campos estiverem certos
void DialogFundos::accept()
{
    if (ui->Nome_2->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Fundo", "Preencha o nome.");
        return;
    }
    if (ui->TipoFundo->currentIndex() == 2 && ui->Limite->value() <= 0) {
        QMessageBox::warning(this, "Fundo", "O limite do cartão precisa ser maior que zero.");
        return;
    }
    QDialog::accept();
}
