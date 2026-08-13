#include "Resistor.h"
#include "Pin.h"
#include "CircuitComponent.h"
#include "SimulationNode.h"
#include "VISystem.h"

#include <iostream>
#include <QPointF>
#include <QRectF>
#include <QVector>

using namespace std;

Resistor::Resistor(double r) : CircuitComponent(QPixmap(":/resources/resistor.png"))
{
    R = r;
    Resistor::initializePins();
}

void Resistor::initializePins()
{
    Pin *pin1 = new Pin(QRectF(0,21,9,9),"leftPin");
    pin1->connectionPoint = QPointF(0,25);
    pin1->componentOwner = this;
    pins.push_back(pin1);

    Pin *pin2 = new Pin(QRectF(116,21,9,9), "rightPin");
    pin2->connectionPoint = QPointF(125,25);
    pin2->componentOwner = this;
    pins.push_back(pin2);
}

void Resistor::setR(double _r)
{
    R = _r;
}

void Resistor::makeEquation(VISystem &s) // G = [g -g; -g g]
{
    if (!positiveNode || !negativeNode)
        return;
    else {
        int p = positiveNode->equationIndex;
        int n = negativeNode->equationIndex;
        double g = 1.0/R;
        if (p != -1) // because I set -1 for GND so pins voltage equal to the refrence voltage
            s.addToMatrix(p,p,g);
        if (n != -1)
            s.addToMatrix(n,n,g);
        if(p != -1 && n != -1) {
            s.addToMatrix(p,n,-g);
            s.addToMatrix(n,p,-g);
        }
    }
}

double Resistor::getR()
{
    return R;
}

double Resistor::getCurrent()
{
    return current;
}

void Resistor::setCurrent(double i)
{
    current = i;
}
