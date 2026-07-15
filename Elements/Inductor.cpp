#include "Inductor.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Inductor::Inductor() : CircuitComponent(QPixmap(":/resources/inductor2.png"))
{
    Inductor::initializePins();
}

void Inductor::initializePins()
{
    // pins.clear();

    pins.emplace_back(QRectF(0,21,9,9),"leftPin");
    pins.emplace_back(QRectF(116,21,9,9),"rightPin");
}
