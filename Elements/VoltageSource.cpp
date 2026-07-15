#include "VoltageSource.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

VoltageSource::VoltageSource() : CircuitComponent(QPixmap(":/resources/voltageSource2.png"))
{
    VoltageSource::initializePins();
}

void VoltageSource::initializePins()
{
    // pins.clear();

    pins.emplace_back(QRectF(21,0,9,9),"posPin");
    pins.emplace_back(QRectF(21,116,9,9),"negPin");
}
