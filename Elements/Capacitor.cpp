#include "Capacitor.h"
#include "Pin.h"
#include "CircuitComponent.h"
#include "SimulationNode.h"
#include "VISystem.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Capacitor::Capacitor(double c) : CircuitComponent(QPixmap(":/resources/capacitor.png"))
{
    C = c;
    Capacitor::initializePins();
}

void Capacitor::initializePins()
{
    Pin *pin1 = new Pin(QRectF(0,21,9,9), "leftPin");
    pin1->connectionPoint = QPointF(0,25);
    pin1->componentOwner = this;
    pins.push_back(pin1);

    Pin *pin2 = new Pin(QRectF(116,21,9,9), "rightPin");
    pin2->connectionPoint = QPointF(125,25);
    pin2->componentOwner = this;
    pins.push_back(pin2);
}

void Capacitor::makeEquation(VISystem &s)
{
    if (!positiveNode || !negativeNode)
        return;

    int p = positiveNode->equationIndex;
    int n = negativeNode->equationIndex;

    double Gc = C/delta_t;

    // conductance matrix
    if (p != -1)
        s.addToMatrix(p, p, Gc);
    if (n != -1)
        s.addToMatrix(n, n, Gc);
    if (p != -1 && n != -1) {
        s.addToMatrix(p, n, -Gc);
        s.addToMatrix(n, p, -Gc);
    }

    double Ieq = Gc * previousVoltage;

    if (p != -1)
        s.addToVector(p, Ieq);
    if (n != -1)
        s.addToVector(n, -Ieq);
}

void Capacitor::setC(double _c)
{
    C = _c;
}

double Capacitor::getC()
{
    return C;
}

void Capacitor::setDelta_t(double dt)
{
    delta_t = dt;
}

double Capacitor::getVoltage()
{
    if (!positiveNode || !negativeNode)
        return 0.0;

    double v_p = positiveNode->isGround ? 0.0 : positiveNode->nodeVoltage;
    double v_n = negativeNode->isGround ? 0.0 : negativeNode->nodeVoltage;

    return v_p - v_n;
}

void Capacitor::updateState()
{
    previousVoltage = getVoltage();
}
