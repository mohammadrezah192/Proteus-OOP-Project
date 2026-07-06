#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QDebug>

#include "CircuitComponent.h"
#include "SchematicScene.h"
#include "SchematicView.h"

using namespace std;

int main(int argc,char *argv[])
{
    QApplication app(argc,argv);

    SchematicScene *scene = new SchematicScene;

    // this function comes from the parent class for setting the scale of the screen
    scene->setSceneRect(-2000,-2000,2000,2000);

    // defining view page here
    SchematicView *view = new SchematicView;
    view->setScene(scene);

    view->resize(1000,600);
    view->setWindowTitle("Schematic Page");

    view->setRenderHint(QPainter::Antialiasing);


    // Loading images:

    QPixmap R(":/resources/r.png");
    // re-scaling the image (it's temporary, I'll edit the photo later)
    // R = R.scaled(250,120,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap C(":/resources/capacitor.png");
    // C = C.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap L(":/resources/l.png");
    // L = L.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap voltage_source(":/resources/vs.png");
    // voltage_source = voltage_source.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap VDC(":/resources/battery.png");
    // VDC = VDC.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    QPixmap GND(":/resources/GND.png");
    // GND = GND.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);


    // adding a resistor to the screen with limited movement
    CircuitComponent *resistor = new CircuitComponent(R);

    scene->addItem(resistor);

    resistor->setPos(-200,-200);

    view->centerOn(resistor);

    // adding a capacitor to the screen with limited movement
    CircuitComponent *capacitor = new CircuitComponent(C);

    scene->addItem(capacitor);

    capacitor->setPos(-220,-220);

    view->centerOn(capacitor);

    // adding a inductor to the screen with limited movement
    CircuitComponent *inductor = new CircuitComponent(L);

    scene->addItem(inductor);

    inductor->setPos(-220,-220);

    view->centerOn(inductor);

    // adding a V_source to the screen with limited movement
    CircuitComponent *V_source = new CircuitComponent(voltage_source);

    scene->addItem(V_source);

    V_source->setPos(-220,-220);

    view->centerOn(V_source);

    // adding a battery to the screen with limited movement
    CircuitComponent *battery = new CircuitComponent(VDC);

    scene->addItem(battery);

    battery->setPos(-220,-220);

    view->centerOn(battery);

    // adding a ground to the screen with limited movement
    CircuitComponent *ground = new CircuitComponent(GND);

    scene->addItem(ground);

    ground->setPos(-220,-220);

    view->centerOn(ground);


    view->show();

    return app.exec();
}
