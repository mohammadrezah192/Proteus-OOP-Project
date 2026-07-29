#include "Pin.h"
#include "CircuitComponent.h"
#include "Node.h"

#include <iostream>

using namespace std;

Pin::Pin(const QRectF& rect, const QString& pinID)
{
    pinBox = rect;
    id = pinID;
    connectionPoint = pinBox.center();
    node = new Node(QPointF());
    node->pins.push_back(this);
    node->isPinNode = true;
    isHighlighted = false;
    isConnected = false;
    componentOwner = nullptr;
}

QPointF Pin::scenePosition()
{
    if (!componentOwner)
        return QPointF();

    return node->scenePos();
}

QPointF Pin::center()
{
    return pinBox.center();
}

void Pin::addWire(Wire *wire)
{
    if (!connectedWires.contains(wire))
        connectedWires.push_back(wire);

    isConnected = true;
}

void Pin::removeWire(Wire *wire)
{
    connectedWires.removeOne(wire);

    isConnected = !connectedWires.isEmpty();
}

QVector<Wire*>& Pin::wires()
{
    return connectedWires;
}
