#include "dialoggerenciar.h"
#include "ui_dialoggerenciar.h"
#include "dialogtransacao.h"
#include "dialogobjetivo.h"
#include "dialogfundos.h"
#include <QMessageBox>
#include <QHeaderView>
#include <QDate>

//ordem das abas no .ui
enum Aba {AbaTransacoes, AbaFundos, AbaObjetivos};

static QString Texto(Data d)
{
    return QDate(d.GetAno(), d.GetMes(), d.GetDia()).toString("dd/MM/yyyy");
}

static QString Dinheiro(double Valor) {return QString("R$ %1").arg(Valor, 0, 'f', 2);}

static void PreencherLinha(QTableWidget* Tabela, int Linha, QStringList Colunas)
{
    for (int c = 0; c < Colunas.size(); c++)
        Tabela->setItem(Linha, c, new QTableWidgetItem(Colunas[c]));
}

static void Cabecalho(QTableWidget* Tabela, QStringList Titulos)
{
    Tabela->setColumnCount(Titulos.size());
    Tabela->setHorizontalHeaderLabels(Titulos);
    Tabela->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    Tabela->verticalHeader()->hide();
}

DialogGerenciar::DialogGerenciar(Pessoa* P, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogGerenciar)
    , m_Pessoa(P)
{
    ui->setupUi(this);

    Cabecalho(ui->TabelaTransacoes, {"Data", "Nome", "Categoria", "Fundo", "Tipo", "Valor"});
    Cabecalho(ui->TabelaFundos, {"Nome", "Tipo", "Abertura", "Saldo"});
    Cabecalho(ui->TabelaObjetivos, {"Nome", "Data limite", "Valor atual", "Valor alvo"});
    PreencherTabelas();

    connect(ui->BotaoEditar, &QPushButton::clicked, this, &DialogGerenciar::Editar);
    connect(ui->BotaoExcluir, &QPushButton::clicked, this, &DialogGerenciar::Excluir);
    connect(ui->BotaoFechar, &QPushButton::clicked, this, &QDialog::accept);
}

DialogGerenciar::~DialogGerenciar()
{
    delete ui;
}

//a linha da tabela e a mesma posicao do vector, por isso a tabela nao pode ser ordenada
void DialogGerenciar::PreencherTabelas()
{
    vector<Transacao>& transacoes = m_Pessoa->GetTransacoes();
    ui->TabelaTransacoes->setRowCount(transacoes.size());
    for (size_t i = 0; i < transacoes.size(); i++) {
        Transacao& t = transacoes[i];
        Fundos* f = m_Pessoa->BuscarFundo(t.GetFundId());
        PreencherLinha(ui->TabelaTransacoes, i, {
            Texto(t.GetData()),
            QString::fromStdString(t.GetNome()),
            QString::fromStdString(t.GetCategoria()),
            f ? QString::fromStdString(f->GetNome()) : "(não existe mais)",
            t.GetTipoTransacao() == TipoTransacao::Entrada ? "Entrada" : "Saída",
            Dinheiro(t.GetValor())});
    }

    vector<Fundos*>& fundos = m_Pessoa->GetFundos();
    ui->TabelaFundos->setRowCount(fundos.size());
    for (size_t i = 0; i < fundos.size(); i++) {
        PreencherLinha(ui->TabelaFundos, i, {
            QString::fromStdString(fundos[i]->GetNome()),
            QString::fromStdString(fundos[i]->Tipo()),
            Texto(fundos[i]->GetAbertura()),
            Dinheiro(fundos[i]->Saldo(transacoes))});
    }

    vector<Objetivo>& objetivos = m_Pessoa->GetObjetivos();
    ui->TabelaObjetivos->setRowCount(objetivos.size());
    for (size_t i = 0; i < objetivos.size(); i++) {
        PreencherLinha(ui->TabelaObjetivos, i, {
            QString::fromStdString(objetivos[i].GetNome()),
            Texto(objetivos[i].GetDataLimite()),
            Dinheiro(objetivos[i].GetValorAtual()),
            Dinheiro(objetivos[i].GetValorAlvo())});
    }

    ui->TabelaTransacoes->clearSelection();
    ui->TabelaFundos->clearSelection();
    ui->TabelaObjetivos->clearSelection();
}

QTableWidget* DialogGerenciar::TabelaAtual()
{
    switch (ui->Abas->currentIndex()) {
    case AbaTransacoes: return ui->TabelaTransacoes;
    case AbaFundos:     return ui->TabelaFundos;
    default:            return ui->TabelaObjetivos;
    }
}

int DialogGerenciar::LinhaSelecionada()
{
    QList<QTableWidgetItem*> itens = TabelaAtual()->selectedItems();
    if (itens.isEmpty()) {
        QMessageBox::information(this, "Gerenciar", "Selecione uma linha primeiro.");
        return -1;
    }
    return itens[0]->row();
}

void DialogGerenciar::Editar()
{
    int linha = LinhaSelecionada();
    if (linha < 0) return;

    switch (ui->Abas->currentIndex()) {
    case AbaTransacoes: {
        DialogTransacao dialog(this);
        dialog.PreencherFundos(m_Pessoa->GetFundos());
        dialog.Preencher(m_Pessoa->GetTransacoes()[linha]);
        if (dialog.exec() != QDialog::Accepted) return;
        m_Pessoa->GetTransacoes()[linha] = dialog.CriarTransacao();
        break;
    }
    case AbaFundos: {
        Fundos* antigo = m_Pessoa->GetFundos()[linha];
        DialogFundos dialog(this);
        dialog.Preencher(antigo);
        if (dialog.exec() != QDialog::Accepted) return;
        //mantem o mesmo id, senao as transacoes desse fundo ficariam orfas
        m_Pessoa->GetFundos()[linha] = dialog.CriarFundo(antigo->GetId());
        delete antigo;
        break;
    }
    default: {
        DialogObjetivo dialog(this);
        dialog.Preencher(m_Pessoa->GetObjetivos()[linha]);
        if (dialog.exec() != QDialog::Accepted) return;
        m_Pessoa->GetObjetivos()[linha] = dialog.CriarObjetivo();
    }
    }

    m_Pessoa->Salvar();
    PreencherTabelas();
}

void DialogGerenciar::Excluir()
{
    int linha = LinhaSelecionada();
    if (linha < 0) return;
    int aba = ui->Abas->currentIndex();

    if (aba == AbaFundos && m_Pessoa->FundoEmUso(m_Pessoa->GetFundos()[linha]->GetId())) {
        QMessageBox::warning(this, "Gerenciar",
            "Este fundo tem transações. Exclua ou mude o fundo delas antes.");
        return;
    }

    if (QMessageBox::question(this, "Gerenciar", "Excluir este item? Não dá para desfazer.") != QMessageBox::Yes)
        return;

    if (aba == AbaTransacoes) {
        vector<Transacao>& v = m_Pessoa->GetTransacoes();
        v.erase(v.begin() + linha);
    }
    else if (aba == AbaFundos) {
        vector<Fundos*>& v = m_Pessoa->GetFundos();
        delete v[linha]; //erase so tira o ponteiro do vector, nao libera o objeto
        v.erase(v.begin() + linha);
    }
    else {
        vector<Objetivo>& v = m_Pessoa->GetObjetivos();
        v.erase(v.begin() + linha);
    }

    m_Pessoa->Salvar();
    PreencherTabelas();
}
