#include "MainWindow.h"
#include "CircuitComponent.h"
#include "SchematicScene.h"
#include "SchematicView.h"
#include "Pin.h"
#include "Resistor.h"
#include "Capacitor.h"
#include "Inductor.h"
#include "Battery.h"
#include "VoltageSource.h"
#include "Ground.h"
#include "Clock.h"
#include "AND.h"

#include <iostream>
#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QDebug>
#include <QStatusBar>
#include <QLabel>

using namespace std;

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    scene = new SchematicScene(this);

    view = new SchematicView(this);

    view->setScene(scene);

    // this function comes from the parent class for setting the scale of the screen (needs to connect with main menu)
    scene->setSceneRect(-2000,-2000,4000,4000);

    setCentralWidget(view);

    status_bar();

    resize(1000,600); // the first view of the window when it opens

    setWindowTitle("Schematic Page");

    view->setRenderHint(QPainter::Antialiasing);

    // bring up a new element (temporery)
    Resistor *resistor = new Resistor();
    addElement(resistor,QPointF(0,0));

    Capacitor *capacitor = new Capacitor();
    addElement(capacitor,QPointF(-75,-75));

    Inductor *inductor = new Inductor();
    addElement(inductor,QPointF(75,75));

    Battery *battery = new Battery();
    addElement(battery,QPointF(75,-75));

    VoltageSource *V_source = new VoltageSource();
    addElement(V_source,QPointF(-75,75));

    Ground *GND = new Ground();
    addElement(GND,QPointF(100,100));

    Clock *clock = new Clock();
    addElement(clock,QPointF(200,200));

    // AND *And = new AND();
    // addElement(And,QPointF(-200,-200));

    view->setDragMode(QGraphicsView::RubberBandDrag); // user can draw a rect in order to multi selecting
}

void MainWindow::addElement(CircuitComponent *component, QPointF position)
{
    scene->addItem(component);
    component->setPos(position);
}

void MainWindow::updateZoomLabel(int percent)
{
    zoomLabel->setText(QString("Zoom: %1%").arg(percent));
}

void MainWindow::updateCursorPosition(const QPointF &position)
{
    int x = qRound(position.x());
    int y = -qRound(position.y()); // I set y negative due to inverse y axis coordinate in graphics

    cursorPositionLabel->setText(QString("X: %1   Y: %2").arg(x).arg(y));
}

void MainWindow::status_bar()
{
    QFont font; // for setting size of status bar notifacations
    font.setPointSize(11);

    // labels for zoom pecentage and position of cursor
    zoomLabel = new QLabel("Zoom: 100%");
    cursorPositionLabel = new QLabel("X: 0    Y: 0");

    // applying the font size
    zoomLabel->setFont(font);
    cursorPositionLabel->setFont(font);

    // add those lables at the bottom of the page permanently
    statusBar()->addPermanentWidget(zoomLabel);
    statusBar()->addPermanentWidget(cursorPositionLabel);

    // connecting signals
    connect(view,&SchematicView::zoomChanging,this,&MainWindow::updateZoomLabel);
    connect(view,&SchematicView::cursorPositionChanging,this,&MainWindow::updateCursorPosition);
}
