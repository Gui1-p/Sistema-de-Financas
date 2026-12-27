# Plano para terminar o Sistema de Finanças

**Situação em 26/12/2026:** etapas 1 a 6 implementadas, compiladas e testadas com o Qt 6.11.1, instalado em `D:\Qt`. O código do projeto tem pequenos ajustes em relação aos trechos abaixo. Os lançamentos do `dados.txt` (1.5) também foram corrigidos.

Regras que você já tinha definido e que o plano segue: Qt Widgets, dados em `.txt`, sem `unique_ptr`, sem `const` nos métodos, Designer para o layout e stylesheet para o ajuste fino.

| Etapa | O que entrega | Tamanho | Depende de |
|---|---|---|---|
| 0 | Ambiente e backup | pequena | nada |
| 1 | Dados que não corrompem | pequena | 0 |
| 2 | Gastos por categoria | média | 1 |
| 3 | Fluxo de caixa | média | 1 |
| 4 | Ver, editar e excluir | grande | 1 |
| 5 | Rendimento e datas de verdade | média | 1 |
| 6 | Acabamento | pequena | nada |

---

## Etapa 0: ambiente e backup

1. Copie `build/Desktop_Qt_6_11_1_MinGW_64_bit_Debug/debug/dados.txt` para fora de `build`. É a única cópia que encontrei no projeto, e o git ignora essa pasta.
2. Reinstale o Qt pelo instalador oficial: **Qt 6.11.1, MinGW 64-bit** e Qt Creator. Não precisa do Qt Charts.
3. Abra `Sistema_Financas.pro`, compile e rode sem mudar nada.
4. Faça commit do que está pendente (tela About). `foto.jpg` e sua matrícula vão junto: confira se o repositório é público antes do push.

**Pronto quando:** o app abre com seus dados antigos.

---

## Etapa 1: proteger os dados

### 1.1 Texto que quebra o arquivo
Um `;` ou Enter digitado em nome ou detalhes desloca os campos da linha. Resolva em um lugar só, em `pessoa.cpp`, acima de `Salvar()`:

```cpp
static QString Campo(string Texto)
{
    QString s = QString::fromStdString(Texto);
    s.replace(';', ',');
    s.replace('\n', ' ');
    s.replace('\r', ' ');
    return s;
}
```

Em `Salvar()`, troque `QString::fromStdString(...)` por `Campo(...)` nos 6 textos livres: nome do fundo; nome, detalhes e categoria da transação; nome e detalhes do objetivo. Não mexa na linha do `tipo`.

### 1.2 Arquivo em lugar fixo
Hoje `"dados.txt"` depende da pasta de onde o app é aberto. Em `pessoa.cpp`:

```cpp
#include <QStandardPaths>
#include <QDir>

static QString CaminhoDados()
{
    QString pasta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(pasta);
    return pasta + "/dados.txt";
}
```

Use `QFile arq(CaminhoDados());` em `Salvar()` e em `Carregar()`. Rode uma vez para criar a pasta, feche o app e copie seu backup para `%APPDATA%\Sistema_Financas\dados.txt`.

### 1.3 Validação nos diálogos
O OK chama `accept()`. Reescrevendo esse método, dá para barrar o fechamento, como um `preventDefault()` no submit. Em `dialogtransacao.h`:

```cpp
public slots:
    void accept() override;
```

Em `dialogtransacao.cpp`, com `#include <QMessageBox>`:

```cpp
void DialogTransacao::accept()
{
    if (ui->Nome->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Transação", "Preencha o nome.");
        return;
    }
    if (ui->Fundo->currentIndex() < 0) {
        QMessageBox::warning(this, "Transação", "Cadastre um fundo antes.");
        return;
    }
    if (ui->Valor->value() <= 0) {
        QMessageBox::warning(this, "Transação", "O valor precisa ser maior que zero.");
        return;
    }
    QDialog::accept();
}
```

Repita o padrão:
- `DialogObjetivo`: nome preenchido e `ValorAlvo` maior que zero. No construtor, `ui->Data->setDate(QDate::currentDate());`, porque hoje abre em 01/01/2000.
- `DialogFundos`: `Nome_2` preenchido e, se `TipoFundo->currentIndex() == 2`, `Limite` maior que zero.

### 1.4 `float` para `double`
`float` perde centavos em valores a partir de cerca de R$ 130 mil. Troque o valor da transação em `transacao.h` (membro, construtor, `GetValor`, `SetValor`), em `transacao.cpp`, em `CriarTransacao()` (remova o `(float)`) e em `Carregar()` (`partes[9].toDouble()`).

### 1.5 Consertar o `dados.txt` atual
Com o app fechado:
- Mercado, Restaurante, Uber e Cinema terminam em `;5`, um fundo que não existe. Provavelmente eram do cartão antigo; o atual é o 6. Se for isso, troque por `;6`.
- Troque `Alimentacao` por `Alimentação` e `Saude` por `Saúde`. Sem isso a Etapa 2 mostra categorias duplicadas.
- Apague as transações de teste (`sla`, `a`, a sem nome), se não forem reais.

**Pronto quando:** você salva uma transação com `;` e Enter nos detalhes, fecha, reabre e tudo volta certo.

---

## Etapa 2: gastos por categoria

### 2.1 Conta, em `Pessoa`
`pessoa.h`: `#include <map>` e `map<string, double> GastosPorCategoria(size_t Mes, size_t Ano);`

```cpp
map<string, double> Pessoa::GastosPorCategoria(size_t Mes, size_t Ano)
{
    map<string, double> gastos;   // como um objeto JS: gastos["Lazer"] += valor
    for (Transacao& T : m_Transacoes) {
        if (T.GetTipoTransacao() != TipoTransacao::Saida) continue;
        if (T.GetData().GetMes() != Mes || T.GetData().GetAno() != Ano) continue;
        gastos[T.GetCategoria()] += T.GetValor();
    }
    return gastos;
}
```

### 2.2 Desenho, em um widget novo
No Qt Creator: *Add New > C++ Class*, nome `GraficoRosca`, base `QWidget`. O `QPainter` funciona como o `canvas` da web.

`graficorosca.h`:

```cpp
#ifndef GRAFICOROSCA_H
#define GRAFICOROSCA_H

#include <QWidget>
#include <map>
#include <string>

using namespace std;

class GraficoRosca : public QWidget
{
    Q_OBJECT
public:
    explicit GraficoRosca(QWidget *parent = nullptr);
    void Definir(map<string, double> Valores);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    map<string, double> m_Valores;
};

#endif
```

`graficorosca.cpp`:

```cpp
#include "graficorosca.h"
#include <QPainter>
#include <QVector>

GraficoRosca::GraficoRosca(QWidget *parent) : QWidget(parent) { setMinimumHeight(110); }

void GraficoRosca::Definir(map<string, double> Valores)
{
    m_Valores = Valores;
    update();                       // pede um novo paintEvent
}

void GraficoRosca::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double total = 0;
    for (auto& par : m_Valores) total += par.second;
    if (total <= 0) {
        p.setPen(QColor(139, 134, 160));
        p.drawText(rect(), Qt::AlignCenter, "Sem gastos neste mês");
        return;
    }

    QVector<QColor> cores = { QColor(168,85,247), QColor(34,211,238), QColor(74,222,128),
                              QColor(251,191,36), QColor(251,113,133), QColor(139,134,160) };
    int espessura = 14;
    int lado = qMin(width() / 2, height()) - espessura;
    if (lado <= 0) return;
    QRect area(espessura / 2, (height() - lado) / 2, lado, lado);

    int inicio = 90 * 16;           // o Qt mede ângulo em 1/16 de grau; 90 = topo
    int i = 0;
    int xLegenda = area.right() + espessura + 6;
    int yLegenda = (height() - (int) m_Valores.size() * 18) / 2;
    QFont fonte = p.font();
    fonte.setPixelSize(11);
    p.setFont(fonte);

    for (auto& par : m_Valores) {
        QColor cor = cores[i % cores.size()];
        int angulo = qRound(par.second / total * 360 * 16);
        p.setPen(QPen(cor, espessura, Qt::SolidLine, Qt::FlatCap));
        p.drawArc(area, inicio, -angulo);
        inicio -= angulo;

        p.setPen(cor);
        p.drawText(xLegenda, yLegenda + i * 18 + 13,
            QString("%1 %2%").arg(QString::fromStdString(par.first))
                             .arg(qRound(par.second / total * 100)));
        i++;
    }
}
```

### 2.3 Ligar na tela
- `mainwindow.h`: `#include "graficorosca.h"`, membro `GraficoRosca* m_Rosca;`
- Construtor, **antes** de `AtualizarDashboard()`:
  `m_Rosca = new GraficoRosca(this);`
  `ui->verticalLayout_5->addWidget(m_Rosca, 1);`
- `AtualizarDashboard()`: `m_Rosca->Definir(m_Pessoa->GastosPorCategoria(hoje.month(), hoje.year()));`

**Pronto quando:** duas saídas de categorias diferentes, com data de hoje, aparecem com percentuais que somam cerca de 100%. Seus dados são de julho, então o card começa vazio.

**Atenção:** o card é estreito. Se a legenda cortar, aumente a primeira coluna do `gridLayout` (`columnstretch`, hoje `3,2,2,2,3`).

---

## Etapa 3: fluxo de caixa

`Entradas(Mes, Ano)` e `Saidas(Mes, Ano)` já fazem a conta. Falta chamar para os últimos 6 meses e desenhar. Crie `GraficoFluxo`, igual à 2.2, com:

```cpp
void Definir(QVector<double> Entradas, QVector<double> Saidas, QStringList Meses);
// membros: m_Entradas, m_Saidas, m_Meses
```

```cpp
void GraficoFluxo::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double maior = 0;
    for (double v : m_Entradas) maior = qMax(maior, v);
    for (double v : m_Saidas)   maior = qMax(maior, v);
    if (maior <= 0) {
        p.setPen(QColor(139, 134, 160));
        p.drawText(rect(), Qt::AlignCenter, "Sem movimentações no período");
        return;
    }

    QRectF area = QRectF(rect()).adjusted(16, 10, -16, -22);   // sobra para os meses
    double passo = area.width() / (m_Meses.size() - 1);

    QPolygonF linhaEntradas, linhaSaidas;
    for (int i = 0; i < m_Meses.size(); i++) {
        double x = area.left() + i * passo;
        // y cresce para baixo, como no canvas
        linhaEntradas << QPointF(x, area.bottom() - m_Entradas[i] / maior * area.height());
        linhaSaidas   << QPointF(x, area.bottom() - m_Saidas[i]   / maior * area.height());
        p.setPen(QColor(139, 134, 160));
        p.drawText(QRectF(x - 20, area.bottom() + 4, 40, 16), Qt::AlignCenter, m_Meses[i]);
    }
    p.setPen(QPen(QColor(74, 222, 128), 2));
    p.drawPolyline(linhaEntradas);
    p.setPen(QPen(QColor(168, 85, 247), 2));
    p.drawPolyline(linhaSaidas);
}
```

Includes: `<QPainter>`, `<QPolygonF>`, `<QVector>`, `<QStringList>`.

Ligue como na 2.3, em `ui->verticalLayout_6`, com um método `AtualizarFluxo()`:

```cpp
void MainWindow::AtualizarFluxo()
{
    QStringList nomes = {"Jan","Fev","Mar","Abr","Mai","Jun","Jul","Ago","Set","Out","Nov","Dez"};
    QVector<double> entradas, saidas;
    QStringList meses;
    for (int i = 5; i >= 0; i--) {
        QDate d = QDate::currentDate().addMonths(-i);
        entradas << m_Pessoa->Entradas(d.month(), d.year());
        saidas   << m_Pessoa->Saidas(d.month(), d.year());
        meses    << nomes[d.month() - 1];
    }
    m_Fluxo->Definir(entradas, saidas, meses);
}
```

Mude o título do card para "Fluxo de caixa: entradas (verde) e saídas (roxo)".

**Pronto quando:** transações de meses diferentes movem os pontos certos.

---

## Etapa 4: ver, editar e excluir

"Ver" e "alterar" estavam nas suas anotações originais e ficaram de fora por causa do prazo.

### 4.1 Tela, no Designer
`DialogGerenciar`, com um `QTabWidget` chamado `Abas` e três abas, cada uma com um `QTableWidget`: `TabelaTransacoes`, `TabelaFundos` e `TabelaObjetivos`. Embaixo, `BotaoEditar`, `BotaoExcluir` e `BotaoFechar`. Nas tabelas: `selectionBehavior = SelectRows`, `selectionMode = SingleSelection`, `editTriggers = NoEditTriggers`. **Não ligue a ordenação**: a linha da tabela é a posição no vector.

Na sidebar, um botão `BotaoGerenciar` ("Gerenciar").

### 4.2 Classe
O construtor recebe `Pessoa* P` e guarda em `m_Pessoa`. Métodos: `PreencherTabelas()`, `Editar()`, `Excluir()`.

### 4.3 Reaproveitar os diálogos para editar
Cada diálogo ganha um `Preencher(...)`, o inverso do `Criar...()`:

```cpp
void DialogTransacao::Preencher(Transacao& T)   // chame depois de PreencherFundos
{
    Data d = T.GetData();
    ui->Nome->setText(QString::fromStdString(T.GetNome()));
    ui->Detalhes->setPlainText(QString::fromStdString(T.GetDetalhes()));
    ui->Categoria->setCurrentText(QString::fromStdString(T.GetCategoria()));
    ui->Data->setDate(QDate(d.GetAno(), d.GetMes(), d.GetDia()));
    ui->EntradaSelect->setChecked(T.GetTipoTransacao() == TipoTransacao::Entrada);
    ui->SaidaSelect->setChecked(T.GetTipoTransacao() == TipoTransacao::Saida);
    ui->FormaPagamento->setCurrentIndex((int) T.GetFormaPagamento());
    ui->Valor->setValue(T.GetValor());
    ui->Fundo->setCurrentIndex(ui->Fundo->findData((qulonglong) T.GetFundId()));
}
```

Ao confirmar: `m_Pessoa->GetTransacoes()[linha] = dialog.CriarTransacao();`, depois `Salvar()` e `PreencherTabelas()`. Objetivo é igual, e editar o valor atual resolve o "guardei mais dinheiro".

Fundo é ponteiro, então preserve o id e libere o antigo:

```cpp
Fundos* antigo = m_Pessoa->GetFundos()[linha];
m_Pessoa->GetFundos()[linha] = dialog.CriarFundo(antigo->GetId());
delete antigo;
```

Faça a edição de fundos **depois da Etapa 5**. Antes dela, `CriarFundo` recalcula as datas e apagaria as originais.

### 4.4 Excluir
Confirme com `QMessageBox::question` e use `v.erase(v.begin() + linha)`. Para fundos, **bloqueie se alguma transação usar aquele id**, senão surgem órfãs como as do fundo 5. Se puder excluir, `delete` no ponteiro antes do `erase`.

### 4.5 Ligar
Na `MainWindow`, abra o diálogo com `exec()` e chame `AtualizarDashboard()` ao voltar. Em `AtualizarCartao()`, trate também o caso sem cartão (Etapa 6), porque agora ele pode ser excluído.

**Pronto quando:** editar e excluir dos três tipos sobrevive a fechar e reabrir, e um fundo em uso não pode ser excluído.

---

## Etapa 5: rendimento e datas de verdade

Você apontou em julho: não é rendimento se colocar 10 mil vira 11 mil na hora.

### 5.1 Rendimento com tempo
Em `classes_auxiliares.h/.cpp`:

```cpp
size_t MesesEntre(Data Inicio, Data Fim)
{
    long total = ((long) Fim.GetAno() - (long) Inicio.GetAno()) * 12
               + ((long) Fim.GetMes() - (long) Inicio.GetMes());
    if (Fim.GetDia() < Inicio.GetDia()) total--;   // mês ainda incompleto
    return total > 0 ? (size_t) total : 0;
}
```

Em `fundos.cpp`, com `#include <cmath>` e `#include <QDate>`:

```cpp
double Poupanca::Saldo(vector<Transacao>& Transacoes)
{
    double base = Fundos::Saldo(Transacoes);
    QDate h = QDate::currentDate();
    size_t meses = MesesEntre(m_Abertura, Data(h.day(), h.month(), h.year()));
    return base * pow(1.0 + m_Rentabilidade / 100.0, meses / 12.0);
}
```

A taxa passa a ser **% ao ano**; mude o rótulo para "Rentabilidade (% ao ano)". CDB (12) e Tesouro (8) já parecem anuais. A Reserva está com 0,5, que parece mensal: seria cerca de 6,17 ao ano.

Simplificação assumida: depósitos posteriores rendem desde a abertura do fundo. O investimento também não para de render no término.

### 5.2 Datas escolhidas por você
Em `dialogfundos.ui`, adicione três `QDateEdit`, cada um em um `QFrame` com label: `Termino`, `Fechamento` e `Vencimento`. Aplique antes um *Lay Out Vertically* no diálogo, para os campos escondidos não deixarem buracos. Em `CriarFundo()`, use essas datas no lugar de `addYears(1)`, `addDays(5)` e `addDays(15)`.

Mostre só o que faz sentido para cada tipo:

```cpp
void DialogFundos::AoMudarTipo(int Tipo)   // 0 poupança, 1 investimento, 2 cartão
{
    ui->frame_10->setVisible(Tipo != 2);         // rentabilidade
    ui->frame_5->setVisible(Tipo != 2);          // valor atual
    ui->frame_8->setVisible(Tipo == 2);          // limite
    ui->FrameTermino->setVisible(Tipo == 1);
    ui->FrameFechamento->setVisible(Tipo == 2);
    ui->FrameVencimento->setVisible(Tipo == 2);
}
```

Ligue com `connect(ui->TipoFundo, &QComboBox::currentIndexChanged, this, &DialogFundos::AoMudarTipo);` e chame `AoMudarTipo(0)` no construtor.

### 5.3 Próximo vencimento do cartão
Hoje aparece sempre a data gravada no cadastro. Em `AtualizarCartao()`, use só o dia:

```cpp
int dia = (int) cartao->GetVencimento().GetDia();
QDate hoje = QDate::currentDate();
QDate mes(hoje.year(), hoje.month(), 1);
QDate proximo(mes.year(), mes.month(), qMin(dia, mes.daysInMonth()));
if (proximo < hoje) {
    mes = mes.addMonths(1);
    proximo = QDate(mes.year(), mes.month(), qMin(dia, mes.daysInMonth()));
}
ui->Vencimento->setText("Vence em " + proximo.toString("dd/MM"));
```

**Pronto quando:** um fundo de R$ 10.000 a 12% aberto hoje mostra 10.000, e aberto há um ano mostra 11.200.

---

## Etapa 6: acabamento

- `widget_3`, no card do cartão, ainda é um retângulo **amarelo**. Troque o fundo pelo degradê: `background-color: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 rgb(168, 85, 247), stop:1 rgb(124, 58, 237));`
- Sem cartão, `AtualizarCartao()` sai sem fazer nada e a tela mostra "TextLabel". No lugar do `return` direto, preencha os textos ("Nenhum cartão cadastrado") e zere a barra.
- Limite estourado: `ui->BarraLimite->setValue(qBound(0, percentual, 100));`, porque a barra ignora valores fora de 0 a 100.
- Títulos: "MainWindow" para "Sistema de Finanças", "Dialog" para o nome de cada tela, "Nova Fundo" para "Novo Fundo".
- No diálogo de transação, o botão `Save` vira `Ok`, como nos outros.

---

## Fora do plano

Páginas separadas na sidebar, busca, relatórios, recorrência, prioridade e fundo ligado ao objetivo, editar perfil, fatura por ciclo e envio ao ESP32.

## Decisões suas

1. O cartão deve abater do **saldo total**? Hoje abate. No mockup ele fica em um painel à parte.
2. Taxa **ao ano**, como na Etapa 5?
3. As quatro compras do fundo 5 são mesmo do cartão atual?
