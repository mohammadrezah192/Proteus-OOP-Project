#include "VoltageSource.h"
#include "Pin.h"
#include "CircuitComponent.h"
#include "SimulationNode.h"
#include "VISystem.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

VoltageSource::VoltageSource(double v) : CircuitComponent(QPixmap(":/resources/voltageSource.png"))
{
    V = v;
    VoltageSource::initializePins();
}

void VoltageSource::initializePins()
{
    Pin *pin1 = new Pin(QRectF(21,0,9,9), "posPin");
    pin1->connectionPoint = QPointF(25,0);
    pin1->componentOwner = this;
    pins.push_back(pin1);

    Pin *pin2 = new Pin(QRectF(21,116,9,9), "negPin");
    pin2->connectionPoint = QPointF(25,125);
    pin2->componentOwner = this;
    pins.push_back(pin2);
}

void VoltageSource::setV(double _v)
{
    V = _v;
}
void VoltageSource::makeEquation(VISystem &s)
{
    int p = positiveNode ? positiveNode->equationIndex : -1;
    int n = negativeNode ? negativeNode->equationIndex : -1;

    int k = currentEquation;

    if (p != -1) {
        s.addToMatrix(p, k, 1);
        s.addToMatrix(k, p, 1);
    }
    if (n != -1) {
        s.addToMatrix(n, k, -1);
        s.addToMatrix(k, n, -1);
    }

    s.addToVector(k, V);
}

void VoltageSource::setCurrentEquation(int index)
{
    currentEquation = index;
}

int VoltageSource::getCurrentEquation()
{
    return currentEquation;
}
