#ifndef GRAFICOFLUXO_H
#define GRAFICOFLUXO_H

#include <QWidget>
#include <QVector>
#include <QStringList>

using namespace std;

class GraficoFluxo : public QWidget
{
    Q_OBJECT

public:
    explicit GraficoFluxo(QWidget *parent = nullptr);

    void Definir(QVector<double> Entradas, QVector<double> Saidas, QStringList Meses);

protected:
    void paintEvent(QPaintEvent *event) override; //o Qt chama sozinho quando precisa redesenhar

private:
    QVector<double> m_Entradas;
    QVector<double> m_Saidas;
    QStringList m_Meses;
};

#endif // GRAFICOFLUXO_H
