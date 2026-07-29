#ifndef PIN_H
#define PIN_H

#include <QObject>
#include <QPointF>
#include <QSizeF>
#include <QRectF>
#include <QString>

// headers
class CircuitComponent;
class Wire;
class Node;

class Pin{
public:
    QRectF pinBox; // the square of each element, like a junction
    QString id; // I decided to give pins an ID, because later I will work on connections and so..
    bool isHighlighted; // turning red
    bool isConnected; // for connection checking

    CircuitComponent* componentOwner; // to define pin of an element for wiring
    QPointF connectionPoint; // local point where wires connect to this pin at the edge of the pin
    Node *node = nullptr;

    Pin(const QRectF& rect, const QString& pinID = "");

    QPointF center(); // returns the center of a pin

    QPointF scenePosition(); // returns the pin's position in the scene

    void addWire(Wire *wire);
    void removeWire(Wire *wire);

    QVector<Wire*>& wires();

    QVector<Wire*> connectedWires; // storing connected wires in this vector
};

#endif // PIN_H
