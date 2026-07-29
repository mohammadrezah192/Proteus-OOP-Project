#ifndef CIRCUITCOMPONENT_H
#define CIRCUITCOMPONENT_H

#include <QGraphicsPixmapItem>
#include <QStyleOptionGraphicsItem>
#include <QVector>

#include "Pin.h"

class CircuitComponent : public QGraphicsPixmapItem{
protected:
    QVector<Pin> pins; // a vector for containing pins

    virtual void initializePins() = 0;

    // these 2 functions are for mouse hover around an element's pin
    void hoverMoveEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;

    // keeping hovered pin pointer, then I can use it in hoverMoveEvent() func.
    Pin* hoveredPin = nullptr;

    static QCursor getPencilCursor(); // getting pencil shape for cursor

    void updatePinNodes();

public:
    CircuitComponent(const QPixmap &pixmap);

    // blue border appears when user select (bounding box)
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    // limit movement will define in itemChange func
    QVariant itemChange(GraphicsItemChange change,const QVariant &value) override;

    // key events
    void keyPressEvent(QKeyEvent *event) override;

    // mouse events
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

    // rotation and mirroring
    virtual void rotate();
    virtual void mirrorHorizontal();
    virtual void mirrorVertical();

    const QVector<Pin>& getPins() const;
};

#endif // CIRCUITCOMPONENT_H
