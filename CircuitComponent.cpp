#include "CircuitComponent.h"
#include "QGraphicsPixmapItem"
#include "SchematicScene.h"

#include <iostream>
#include <cmath>
#include <QStyleOptionGraphicsItem>
#include <QKeyEvent>
#include <QPainter>
#include <QGraphicsSceneMouseEvent>

using namespace std;

CircuitComponent::CircuitComponent(const QPixmap &pixmap) : QGraphicsPixmapItem(pixmap)
{
    setFlag(QGraphicsPixmapItem::ItemIsMovable); // for dragging the element
    setFlag(ItemIsSelectable); // selecting the element
    setFlag(ItemSendsGeometryChanges); // calls itemChange function
    setFlag(ItemIsFocusable); // to allow keyboard actions

    setCursor(Qt::OpenHandCursor); // opne hand cursor shape for selecting

    setTransformOriginPoint(boundingRect().center()); // rotating will accur with respect to the element origin
    updatePinNodes();
    setAcceptHoverEvents(true); // for pins changing color (for wire)
}

QCursor CircuitComponent::getPencilCursor()
{
    QCursor cursor(QPixmap(":/resources/pencil.png").scaled(32,32, Qt::KeepAspectRatio, Qt::SmoothTransformation),2,30);

    return cursor;
}

void CircuitComponent::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    // deleting Qt default bounding box
    QStyleOptionGraphicsItem new_option(*option);
    new_option.state &= ~QStyle::State_Selected;

    QGraphicsPixmapItem::paint(painter, &new_option, widget);

    if (isSelected()) {
        QPen pen(QColor(38,96,145,255)); // color of the border
        pen.setWidth(2); // width of the border
        // pen.setStyle(Qt::DashDotDotLine);
        // pen.setStyle(Qt::DashLine);
        pen.setStyle(Qt::DotLine); // style of the border

        painter->setPen(pen);

        painter->setBrush(QColor(0,189,255,40)); // inside color of the border (light blue)

        // painter->drawRect(boundingRect());
        painter->drawRoundedRect(boundingRect(),8,8); // drawing the border in a smooth way
    }
    for (const Pin &pin : pins) {
        if(pin.isHighlighted) {
            painter->setBrush(Qt::red);
            painter->setPen(Qt::NoPen);

            painter->drawRect(pin.pinBox);
        }
    }
}

QVariant CircuitComponent::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionChange && scene()) {
        // here I turned the value into QpointF type
        QPointF point = value.toPointF();

        const int gridsize = 25;

        // first, I round the point position(x,y) with respect to the gridsize and then (* gridsize) ==> x and y will be a multiplier of gridsize
        qreal x = round(point.x()/gridsize)*gridsize;
        qreal y = round(point.y()/gridsize)*gridsize;

        return QPointF(x,y);
    }

    if(change == ItemPositionHasChanged) {
        for(Pin &pin : pins) { // updating the wire position while moving
            for(Wire *wire : pin.connectedWires)
                wire->updatePosition();
        }
        updatePinNodes();
    }

    return QGraphicsPixmapItem::itemChange(change,value);
}

void CircuitComponent::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete) { // deleting one element which is selected
        delete this;
        return;
    }
    else if (event->key() == Qt::Key_R) { // rotating with R key
        rotate();
    }
    else if (event->key() == Qt::Key_H) { // mirroring with H key for horizontal mirroring
        this->mirrorHorizontal();
    }
    else if (event->key() == Qt::Key_V) { // mirroring with V key for vertical mirroring
        this->mirrorVertical();
    }
    else
        QGraphicsPixmapItem::keyPressEvent(event);
}

void CircuitComponent::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && hoveredPin) { // when hovered pin clicked to wiring...
        // qDebug() << "Pin:" << hoveredPin->id << " clicked!\n";

        SchematicScene *schematic = dynamic_cast<SchematicScene*>(scene());
        if (schematic)
            schematic->getWireManager()->pinClicked(hoveredPin);

        event->accept();
        return;
    }
    else
        setCursor(Qt::ClosedHandCursor); // when an element selected and user wants to drag

    QGraphicsPixmapItem::mousePressEvent(event);
}

void CircuitComponent::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    if (hoveredPin) // setting cursor to pen style
        setCursor(getPencilCursor());
    else
        setCursor(Qt::OpenHandCursor); // when an element de-selected it would be back to normal

    QGraphicsPixmapItem::mouseReleaseEvent(event);
}

void CircuitComponent::rotate()
{
    this->setRotation(this->rotation() + 90);
    updatePinNodes();
    for(Pin &pin : pins) { // updating the wire position while rotating
        for(Wire *wire : pin.connectedWires)
            wire->updatePosition();
    }
    update(); // comes from QGraphicsItem class which means the item needs to be repainted
}

void CircuitComponent::mirrorHorizontal() // mirroring should fix
{
    QTransform transfer = transform();

    transfer.scale(-1,1);

    setTransform(transfer);
    updatePinNodes();

    for(Pin &pin : pins) { // updating the wire position while mirroring
        for(Wire *wire : pin.connectedWires)
            wire->updatePosition();
    }

    update(); // means the item needs to be repainted
}

void CircuitComponent::mirrorVertical() // mirroring should fix
{
    QTransform transfer = transform();

    transfer.scale(1,-1);

    setTransform(transfer);
    updatePinNodes();

    for(Pin &pin : pins) { // updating the wire position while mirroring
        for(Wire *wire : pin.connectedWires)
            wire->updatePosition();
    }

    update(); // means the item needs to be repainted
}

const QVector<Pin>& CircuitComponent::getPins() const
{
    return pins;
}

void CircuitComponent::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{
    hoveredPin = nullptr;

    QPointF cursor = event->pos();

    bool changed = false;
    bool cursorOnPin = false;

    for (Pin &pin : pins) {
        bool isInside = pin.pinBox.contains(cursor);
        if (isInside) {
            cursorOnPin = true;
            hoveredPin = &pin;
        }

        if (pin.isHighlighted != isInside) {
            pin.isHighlighted = isInside;
            changed = true;
        }
    }

    if (cursorOnPin)
        setCursor(getPencilCursor()); // cursor with pencil shape here
    else
        setCursor(Qt::OpenHandCursor); // otherwise the cursor's shape will be open hand

    if (changed)
        update(); // means the item needs to be repainted

    QGraphicsPixmapItem::hoverMoveEvent(event);
}

void CircuitComponent::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    for (Pin &pin : pins)
        pin.isHighlighted = false;

    update(); // means the item needs to be repainted

    QGraphicsPixmapItem::hoverLeaveEvent(event);
}

void CircuitComponent::updatePinNodes()
{
    for (Pin &pin : pins) {
        if (pin.node)
            pin.node->setPos(mapToScene(pin.connectionPoint));
    }
}
