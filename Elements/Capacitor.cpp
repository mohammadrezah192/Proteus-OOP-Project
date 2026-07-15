#include "Capacitor.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Capacitor::Capacitor() : CircuitComponent(QPixmap(":/resources/capacitor2.png"))
{
    Capacitor::initializePins();
}

void Capacitor::initializePins()
{
    // pins.clear();

    pins.emplace_back(QRectF(0,21,9,9),"leftPin");
    pins.emplace_back(QRectF(116,21,9,9),"rightPin");
}
