#include "graficofluxo.h"
#include <QPainter>
#include <QPolygonF>

GraficoFluxo::GraficoFluxo(QWidget *parent) : QWidget(parent) { setMinimumHeight(110); }

void GraficoFluxo::Definir(QVector<double> Entradas, QVector<double> Saidas, QStringList Meses)
{
    m_Entradas = Entradas;
    m_Saidas = Saidas;
    m_Meses = Meses;
    update();
}

void GraficoFluxo::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double maior = 0;
    for (double v : m_Entradas) maior = qMax(maior, v);
    for (double v : m_Saidas)   maior = qMax(maior, v);
    if (maior <= 0 || m_Meses.size() < 2) {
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
