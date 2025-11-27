#include "parcial_2024.h"
#include "ui_parcial_2024.h"
#include <math.h>
#include <QDebug>
#include "muParser.h"
#include <QDataStream>
#include <QFileDialog>


parcial_2024::parcial_2024(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::parcial_2024)
{
    ui->setupUi(this);
    connect(ui->plot_boton,SIGNAL( clicked() ) ,this, SLOT(plot()) );
    connect(ui->potencia_boton,SIGNAL( clicked() ) ,this, SLOT(potencia()) );
}

parcial_2024::~parcial_2024()
{
    delete ui;
}

void parcial_2024::rms()
{
    Vrms=sqrt( 1.00/(T[T.size()-1]-T[0]) *integral(V));
    Irms=sqrt( 1.00/(T[T.size()-1]-T[0])*integral(I));
    qDebug()<<"Vrms"<<Vrms;
    qDebug()<<"Irms"<<Irms;
}

double parcial_2024::integral(QVector<double> V)
{
    double A=0;
    double dx=0;
    dx=T[1]-T[0];

    for(int i=0;i<T.size()-1;i++){
        A=A+(dx/2)*(V[i]*V[i]+V[i+1]*V[i+1]);
        //qDebug()<<A;
    }
    return A;
}

double parcial_2024::phi()
{
    double rV,rI,m;
    int bandera=0;
    for(int i=0;i<T.size();i++){
        if(abs(V[i])< 0.00001 ||( V[i]<0 && V[i+1]>0 )){
            if(abs(V[i])< 0.00001)
            rV=V[i];
            if( V[i]<0 && V[i+1]>0 ){
            m=(V[i+1]-V[i])/(T[i+1]-T[i]);
                rV=T[i]-V[i]/m;
            }
            bandera++;
        }
        if(abs(I[i])< 0.00001 ||( I[i]<0 && I[i+1]>0 )){
            if(abs(I[i])< 0.00001)
                rV=V[i];
            if( I[i]<0 && I[i+1]>0 ){
                m=(I[i+1]-I[i])/(T[i+1]-T[i]);
                rV=T[i]-I[i]/m;
            }
            bandera++;
        }
        if(bandera==2){
            qDebug()<<"tiempo de desfase"<<abs(rI-rV);
            qDebug()<<"phi"<<abs(rI-rV)*3.14/0.01;
            return abs(rI-rV)*3.14/0.01;
        }

    }
    if(bandera!=2){
        bandera=0;
    for(int i=0;i<T.size();i++){
        if(abs(V[i])< 0.00001 ||( V[i]>0 && V[i+1]<0 )){
            if(abs(V[i])< 0.00001)
                rV=V[i];
            if( V[i]>0 && V[i+1]<0 ){
                m=(V[i+1]-V[i])/(T[i+1]-T[i]);
                rV=T[i]-V[i]/m;
            }
            bandera++;
        }
        if(abs(I[i])< 0.00001 ||( I[i]<0 && I[i+1]>0 )){
            if(abs(I[i])< 0.00001)
                rV=V[i];
            if( I[i]<0 && I[i+1]>0 ){
                m=(I[i+1]-I[i])/(T[i+1]-T[i]);
                rV=T[i]-I[i]/m;
            }
            bandera++;
        }
        if(bandera==2){
            qDebug()<<"tiempo de desfase"<<abs(rI-rV);
            qDebug()<<"phi"<<abs(rI-rV)*3.14/0.01;

            return abs(rI-rV)*3.14/0.01;
        }

    }
    }
}



void parcial_2024::plot()
{
    guard=QFileDialog::getOpenFileName(this,"abrir archivo","","archivo de datos (*dat);;todos los archivos (*.*)");
    QFile file(guard);
    if(file.open(QFile::ReadOnly)){
        QDataStream codigo(&file);
    }
    FILE *a=fopen(guard.toStdString().c_str(),"rb");
    if(a==NULL){
        qDebug()<<"error en abrir archivo";
    }

    struct datos{
        double Time;
        double Tension;
        double Corriente;
    }*D;
    fseek(a,0,SEEK_END);
    int size=ftell(a);
    fseek(a,0,SEEK_SET);
    int obj_dat=size/sizeof(struct datos);

    D = new struct datos[obj_dat];
    V.resize(obj_dat);
    I.resize(obj_dat);
    T.resize(obj_dat);

    int n=fread(D,sizeof(struct datos),obj_dat,a);
    if(n!=obj_dat){
        qDebug()<<"error en cargar datos";
    }
    for(int i =0; i<obj_dat;i++){
        //qDebug()<<i<<"V:"<<D[i].Tension<<"I:"<<D[i].Corriente<<"T:"<<D[i].Time;
        V[i]=D[i].Tension;
        T[i]=D[i].Time;
        I[i]=D[i].Corriente;
    }
    if(ui->plot->graphCount()==0){
    ui->plot->addGraph();
    ui->plot->addGraph();
    }
    ui->plot->graph(0)->setData(T,V);
    ui->plot->graph(1)->setData(T,I);
    ui->plot->rescaleAxes();

    ui->plot->replot();

    fclose(a);
}

void parcial_2024::potencia()
{
    rms();
    P=Vrms*Irms*cos(phi());
    ui->potencia_display->display(P);


}
