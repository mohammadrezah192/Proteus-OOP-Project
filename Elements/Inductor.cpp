#include "Inductor.h"
#include "Pin.h"
#include "CircuitComponent.h"
#include "SimulationNode.h"
#include "VISystem.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Inductor::Inductor(double l) : CircuitComponent(QPixmap(":/resources/inductor.png"))
{
    L = l;
    Inductor::initializePins();
}

void Inductor::initializePins()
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

void Inductor::makeEquation(VISystem &s)
{
    if (!positiveNode || !negativeNode)
        return;

    int p = positiveNode->equationIndex;
    int n = negativeNode->equationIndex;

    double Gl = delta_t / L;

    if (p != -1)
        s.addToMatrix(p, p, Gl);
    if (n != -1)
        s.addToMatrix(n, n, Gl);
    if (p != -1 && n != -1) {
        s.addToMatrix(p, n, -Gl);
        s.addToMatrix(n, p, -Gl);
    }

    if (p != -1)
        s.addToVector(p, -previousCurrent);

    if (n != -1)
        s.addToVector(n, previousCurrent);
}

void Inductor::setL(double _l)
{
    L = _l;
}

double Inductor::getL()
{
    return L;
}

void Inductor::setDelta_t(double dt)
{
    delta_t = dt;
}

double Inductor::getCurrent()
{
    if (!positiveNode || !negativeNode)
        return previousCurrent;

    double v_p = positiveNode->isGround ? 0.0 : positiveNode->nodeVoltage;
    double v_n = negativeNode->isGround ? 0.0 : negativeNode->nodeVoltage;

    double InductorVoltage = v_p - v_n;

    return previousCurrent + (delta_t / L) * InductorVoltage;
}

void Inductor::updateState()
{
    previousCurrent = getCurrent();
}
