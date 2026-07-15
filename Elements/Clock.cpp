#include "Clock.h"
#include "Pin.h"
#include "CircuitComponent.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Clock::Clock() : CircuitComponent(QPixmap(":/resources/clock.png"))
{
    Clock::initializePins();
}

void Clock::initializePins()
{
    // pins.clear();

    pins.emplace_back(QRectF(141,46,9,9),"pin");
}
