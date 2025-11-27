#ifndef PARCIAL_2_24_H
#define PARCIAL_2_24_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class parcial_2024;
}
QT_END_NAMESPACE

class parcial_2024 : public QMainWindow
{
    Q_OBJECT

public:
    parcial_2024(QWidget *parent = nullptr);
    ~parcial_2024();
    void rms();
    double integral(QVector<double> V);
    double phi();

public slots:
    void plot();
    void potencia();





private:
    Ui::parcial_2024 *ui;
    QVector<double> V,I,T;
    QString guard;
    double Vrms,Irms,P;
};
#endif // PARCIAL_2_24_H
