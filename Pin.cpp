#include "Pin.h"

#include <iostream>

using namespace std;

Pin::Pin(const QRectF& rect, const QString& pinID)
{
    pinBox = rect;
    id = pinID;
    isHighlighted = false;
    isConnected = false;
}

QPointF Pin::center() const
{
    return pinBox.center();
}
