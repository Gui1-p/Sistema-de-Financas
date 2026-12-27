#include "dialogtransacao.h"
#include "ui_dialogtransacao.h"
#include <QMessageBox>

DialogTransacao::DialogTransacao(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogTransacao)
{
    ui->setupUi(this);

    ui->Data->setDate(QDate::currentDate());
    ui->EntradaSelect->setChecked(true);

    ui->Categoria->addItems({"Moradia","Alimentação","Transporte","Lazer","Saúde","Outros"});
    ui->FormaPagamento->addItems({"Dinheiro","Débito","Pix","Cartao","Transferencia"});
}

DialogTransacao::~DialogTransacao()
{
    delete ui;
}

void DialogTransacao::PreencherFundos(vector<Fundos*>& ListaFundos)
{
    ui->Fundo->clear();
    for (Fundos* f : ListaFundos)
        ui->Fundo->addItem(QString::fromStdString(f->GetNome()), (qulonglong) f->GetId());
    //casting pra um tipo melhor aceito pelo qt, é um int de 64 bits sem sinal
}

Transacao DialogTransacao::CriarTransacao()
{
    QDate d = ui->Data->date();

    TipoTransacao tipo = ui->EntradaSelect->isChecked() ? TipoTransacao::Entrada : TipoTransacao::Saida;

    return Transacao(
        ui->Nome->text().toStdString(),
        ui->Detalhes->toPlainText().toStdString(),
        ui->Categoria->currentText().toStdString(),
        Data(d.day(), d.month(), d.year()),
        tipo,
        static_cast<FormaPagamento>(ui->FormaPagamento->currentIndex()),
        ui->Valor->value(),
        ui->Fundo->currentData().toULongLong() //o id sendo reconvertido para size_t
        );
}

//deve ser chamado depois de PreencherFundos, senao o combo ainda esta vazio
void DialogTransacao::Preencher(Transacao& T)
{
    setWindowTitle("Editar Transação");
    ui->label_2->setText("Editar Transação");

    QString categoria = QString::fromStdString(T.GetCategoria());
    if (ui->Categoria->findText(categoria) < 0) ui->Categoria->addItem(categoria);

    Data d = T.GetData();
    ui->Nome->setText(QString::fromStdString(T.GetNome()));
    ui->Detalhes->setPlainText(QString::fromStdString(T.GetDetalhes()));
    ui->Categoria->setCurrentText(categoria);
    ui->Data->setDate(QDate(d.GetAno(), d.GetMes(), d.GetDia()));
    if (T.GetTipoTransacao() == TipoTransacao::Entrada) ui->EntradaSelect->setChecked(true);
    else ui->SaidaSelect->setChecked(true);
    ui->FormaPagamento->setCurrentIndex((int) T.GetFormaPagamento());
    ui->Valor->setValue(T.GetValor());
    ui->Fundo->setCurrentIndex(ui->Fundo->findData((qulonglong) T.GetFundId())); //-1 se o fundo nao existe mais
}

//so fecha o dialog se os campos estiverem certos
void DialogTransacao::accept()
{
    if (ui->Nome->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Transação", "Preencha o nome.");
        return;
    }
    if (ui->Fundo->currentIndex() < 0) {
        QMessageBox::warning(this, "Transação", "Escolha um fundo. Se a lista estiver vazia, registre um fundo antes.");
        return;
    }
    if (ui->Valor->value() <= 0) {
        QMessageBox::warning(this, "Transação", "O valor precisa ser maior que zero.");
        return;
    }
    QDialog::accept();
}
