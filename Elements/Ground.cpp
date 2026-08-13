#include "Ground.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Ground::Ground() : CircuitComponent(QPixmap(":/resources/GND.png"))
{
    Ground::initializePins();
}

void Ground::initializePins()
{
    Pin *pin = new Pin(QRectF(21, 0, 9, 9),"ground");

    pin->connectionPoint = QPointF(25, 0);
    pin->componentOwner = this;
    pins.push_back(pin);
}
