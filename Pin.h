#ifndef PIN_H
#define PIN_H

#include <QObject>
#include <QPointF>
#include <QSizeF>
#include <QRectF>
#include <QString>

// headers
class CircuitComponent;

class Pin{
public:
    QRectF pinBox; // the square of each element, like a junction

    QString id; // I decided to give pins an ID, because later I will work on connections and so..

    bool isHighlighted = false; // turning red

    bool isConnected = false; // for connection checking

    CircuitComponent* componentOwner = nullptr; // to define pin of an element for wiring


    Pin(const QRectF& rect, const QString& pinID = "");

    QPointF center() const; // returns the center of a pin

    QPointF scenePosition() const;
};

#endif // PIN_H
