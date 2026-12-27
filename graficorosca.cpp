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
    int lado = qMin(width() * 2 / 5, height()) - espessura; //o resto da largura fica para a legenda
    if (lado <= 0) return;
    QRect area(espessura / 2, (height() - lado) / 2, lado, lado);

    int inicio = 90 * 16;           // o Qt mede ângulo em 1/16 de grau; 90 = topo
    int i = 0;
    int xLegenda = area.right() + espessura;
    int yLegenda = (height() - (int) m_Valores.size() * 18) / 2;
    QFont fonte = p.font();
    fonte.setPixelSize(10);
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
