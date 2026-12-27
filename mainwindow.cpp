#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QDate>
#include "dialoggerenciar.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->AreaMetas->setLayout(new QVBoxLayout(ui->AreaMetas));
    ui->FundosRegistrados->setLayout(new QVBoxLayout(ui->FundosRegistrados));

    m_Pessoa = new Pessoa("Guilherme", Data(15, 1, 2006));

    m_Pessoa->Carregar();

    m_Rosca = new GraficoRosca(this);
    ui->verticalLayout_5->addWidget(m_Rosca, 1);
    m_Fluxo = new GraficoFluxo(this);
    ui->verticalLayout_6->addWidget(m_Fluxo, 1);

    AtualizarDashboard();

    //são basicamente funções de callback de um subscriber em um node do ROS2
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::AoAdicionarTransacao);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::AoAdicionarObjetivo);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &MainWindow::AoRegistrarFundo);
    connect(ui->BotaoGerenciar, &QPushButton::clicked, this, &MainWindow::AoGerenciar);
}

MainWindow::~MainWindow()
{
    delete m_Pessoa;
    delete ui;
}


void MainWindow::AtualizarDashboard()
{
    ui->Nome->setText(QString("Olá, %1").arg(QString::fromStdString(m_Pessoa->GetNome())));
    ui->SaldoTotal->setText(QString("R$ %1").arg(m_Pessoa->SaldoTotal(), 0, 'f', 2));
    QDate hoje = QDate::currentDate();
    ui->Entradas->setText(QString("R$ %1").arg(m_Pessoa->Entradas(hoje.month(), hoje.year()), 0, 'f', 2));
    ui->Saidas->setText(QString("R$ %1").arg(m_Pessoa->Saidas(hoje.month(), hoje.year()), 0, 'f', 2));

    AtualizarMetas();
    AtualizarFundos();
    AtualizarCartao();
    AtualizarFluxo();
    m_Rosca->Definir(m_Pessoa->GastosPorCategoria(hoje.month(), hoje.year()));
}

void MainWindow::AoAdicionarTransacao()
{
    DialogTransacao dialog(this);
    dialog.PreencherFundos(m_Pessoa->GetFundos());

    if (dialog.exec() == QDialog::Accepted) {
        m_Pessoa->AdicionarTransacao(dialog.CriarTransacao());
        m_Pessoa->Salvar();
        AtualizarDashboard();
    }
}

void MainWindow::AoAdicionarObjetivo()
{
    DialogObjetivo dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        m_Pessoa->AdicionarObjetivo(dialog.CriarObjetivo());
        m_Pessoa->Salvar();
        AtualizarDashboard();
    }
}

void MainWindow::AoRegistrarFundo()
{
    DialogFundos dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        m_Pessoa->AdicionarFundo(dialog.CriarFundo(m_Pessoa->GerarId()));
        m_Pessoa->Salvar();
        AtualizarDashboard();
    }
}

void MainWindow::AoGerenciar()
{
    DialogGerenciar dialog(m_Pessoa, this);
    dialog.exec();
    AtualizarDashboard(); //o dialog ja salvou, aqui so redesenha
}



void MainWindow::AtualizarMetas()
{
    QLayout* lay = ui->AreaMetas->layout();

    //limpa os itens antigos
    QLayoutItem* item;
    while ((item = lay->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    for (Objetivo& o : m_Pessoa->GetObjetivos()) {
        int percentual = 0;
        if (o.GetValorAlvo() > 0) // evita divisão por zero
            percentual = (int)((o.GetValorAtual() / o.GetValorAlvo()) * 100);
        if (percentual > 100) percentual = 100;

        QProgressBar* barra = new QProgressBar();
        barra->setRange(0, 100);
        barra->setValue(percentual);
        barra->setFormat(QString("%1 — R$ %2 / R$ %3  (%p%)")
            .arg(QString::fromStdString(o.GetNome()))
            .arg(o.GetValorAtual(), 0, 'f', 2)
            .arg(o.GetValorAlvo(), 0, 'f', 2));
        lay->addWidget(barra);
    }

}

void MainWindow::AtualizarFundos()
{
    QLayout* lay = ui->FundosRegistrados->layout();
    if (!lay) return;

    // limpa os itens antigos
    QLayoutItem* item;
    while ((item = lay->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    for (Fundos* f : m_Pessoa->GetFundos()) {
        double saldo = f->Saldo(m_Pessoa->GetTransacoes());

        QLabel* linha = new QLabel(QString("[%1] %2        R$ %3")
            .arg(QString::fromStdString(f->Tipo()))
            .arg(QString::fromStdString(f->GetNome()))
            .arg(saldo, 0, 'f', 2));
        lay->addWidget(linha);
    }
}

void MainWindow::AtualizarCartao()
{
    CartaoCredito* cartao = m_Pessoa->AcharCartao();
    if (!cartao) { //sem cartão cadastrado
        ui->ValorFatura->setText("Nenhum cartão");
        ui->BarraLimite->setValue(0);
        ui->LimiteInfo->setText("");
        ui->Disponivel->setText("");
        ui->Vencimento->setText("Registre um fundo do tipo cartão");
        return;
    }

    vector<Transacao>& Movimentacao = m_Pessoa->GetTransacoes();
    int percentual = (int) cartao->PercentualLimiteUsado(Movimentacao);

    ui->ValorFatura->setText(QString("R$ %1").arg(cartao->Fatura(Movimentacao), 0, 'f', 2));
    ui->BarraLimite->setRange(0, 100);
    ui->BarraLimite->setValue(qBound(0, percentual, 100)); //a barra ignora valores fora do intervalo
    ui->LimiteInfo->setText(QString("Limite usado · %1%").arg(percentual));
    ui->Disponivel->setText(QString("R$ %1 disponível").arg(cartao->LimiteDisponivel(Movimentacao), 0, 'f', 2));

    //do vencimento só o dia importa: procura a próxima vez que ele acontece
    int dia = (int) cartao->GetVencimento().GetDia();
    QDate hoje = QDate::currentDate();
    QDate mes(hoje.year(), hoje.month(), 1);
    QDate proximo(mes.year(), mes.month(), qMin(dia, mes.daysInMonth()));
    if (proximo < hoje) {
        mes = mes.addMonths(1);
        proximo = QDate(mes.year(), mes.month(), qMin(dia, mes.daysInMonth()));
    }
    ui->Vencimento->setText("Vence em " + proximo.toString("dd/MM"));
}

//entradas e saídas dos últimos 6 meses, do mais antigo para o atual
void MainWindow::AtualizarFluxo()
{
    QStringList nomes = {"Jan","Fev","Mar","Abr","Mai","Jun","Jul","Ago","Set","Out","Nov","Dez"};
    QVector<double> entradas, saidas;
    QStringList meses;
    for (int i = 5; i >= 0; i--) {
        QDate d = QDate::currentDate().addMonths(-i);
        entradas << m_Pessoa->Entradas(d.month(), d.year());
        saidas << m_Pessoa->Saidas(d.month(), d.year());
        meses << nomes[d.month() - 1];
    }
    m_Fluxo->Definir(entradas, saidas, meses);
}
