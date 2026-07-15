#include "Battery.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Battery::Battery() : CircuitComponent(QPixmap(":/resources/battery2.png"))
{
    Battery::initializePins();
}

void Battery::initializePins()
{
    // pins.clear();

    pins.emplace_back(QRectF(21,0,9,9),"posPin");
    pins.emplace_back(QRectF(21,116,9,9),"negPin");
}
