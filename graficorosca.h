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
    void paintEvent(QPaintEvent *event) override; //o Qt chama sozinho quando precisa redesenhar

private:
    map<string, double> m_Valores;
};

#endif // GRAFICOROSCA_H
