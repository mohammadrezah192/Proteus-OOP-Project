#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QDebug>

#include "CircuitComponent.h"
#include "SchematicScene.h"

int main(int argc,char *argv[])
{
    QApplication app(argc,argv);

    SchematicScene *scene = new SchematicScene;

    // this function comes from the parent class for setting the scale of the screen
    scene->setSceneRect(-1000,-1000,1000,1000);

    QGraphicsView *view = new QGraphicsView(scene);

    view->resize(800,500);
    view->setWindowTitle("Schematic Page");

    view->setRenderHint(QPainter::Antialiasing);


    // Loading images:

    QPixmap R(":/resources/resistor.png");
    // re-scaling the image (it's temporary, I'll edit the photo later)
    R = R.scaled(250,120,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap C(":/resources/capacitor.png");
    C = C.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap L(":/resources/inductor.png");
    L = L.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap voltage_source(":/resources/voltage_source.png");
    voltage_source = voltage_source.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap VDC(":/resources/VDC_source.png");
    VDC = VDC.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap GND(":/resources/GND.png");
    GND = GND.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);


    // adding a resistor to the screen with limited movement
    CircuitComponent *resistor = new CircuitComponent(R);

    scene->addItem(resistor);

    resistor->setPos(-200,-200);

    view->centerOn(resistor);

    // adding a capacitor to the screen with limited movement
    CircuitComponent *capacitor = new CircuitComponent(C);

    scene->addItem(capacitor);

    capacitor->setPos(-200,-200);

    view->centerOn(capacitor);

    view->show();

    return app.exec();
}