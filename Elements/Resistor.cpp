#include "Resistor.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Resistor::Resistor() : CircuitComponent(QPixmap(":/resources/resistor2.png"))
{
    Resistor::initializePins();
}

void Resistor::initializePins()
{
    // pins.clear();

    pins.emplace_back(QRectF(0,21,9,9),"leftPin");
    pins.emplace_back(QRectF(116,21,9,9),"rightPin");
}
