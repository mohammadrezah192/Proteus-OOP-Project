#include "MainWindow.h"
#include "CircuitComponent.h"
#include "SchematicScene.h"
#include "SchematicView.h"

#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QDebug>
#include <QStatusBar>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    scene = new SchematicScene(this);

    view = new SchematicView(this);

    view->setScene(scene);

    // this function comes from the parent class for setting the scale of the screen
    scene->setSceneRect(-2000,-2000,4000,4000);

    setCentralWidget(view);

    status_bar();

    resize(1000,600);

    setWindowTitle("Schematic Page");

    view->setRenderHint(QPainter::Antialiasing);


    addElement(":/resources/resistor2.png", QPointF(-200,-200));
    addElement(":/resources/inductor2.png", QPointF(-200,-200));
    addElement(":/resources/capacitor2.png", QPointF(-200,-200));
    addElement(":/resources/GND2.png", QPointF(-200,-200));
    addElement(":/resources/voltageSource2.png", QPointF(-200,-200));
    addElement(":/resources/battery2.png", QPointF(-200,-200));

    view->setDragMode(QGraphicsView::RubberBandDrag); // user can draw a rect in order to multi select
}

void MainWindow::addElement(const QString &resource, const QPointF &position)
{
    // loading the image
    QPixmap element(resource);

    // adding it to the screen with limited movement
    CircuitComponent *component = new CircuitComponent(element);

    scene->addItem(component);

    component->setPos(position);

    view->centerOn(component);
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