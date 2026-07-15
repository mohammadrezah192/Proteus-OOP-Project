#include "Ground.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Ground::Ground() : CircuitComponent(QPixmap(":/resources/GND2.png"))
{
    Ground::initializePins();
}

void Ground::initializePins()
{
    // pins.clear();

    pins.emplace_back(QRectF(21,0,9,9),"pin");
}
