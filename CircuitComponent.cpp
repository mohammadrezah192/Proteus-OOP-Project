#include "CircuitComponent.h"
#include "QGraphicsPixmapItem"

#include <cmath>
#include <QStyleOptionGraphicsItem>
#include <QKeyEvent>
#include <QPainter>

using namespace std;

CircuitComponent::CircuitComponent(const QPixmap &pixmap) : QGraphicsPixmapItem(pixmap)
{
    setFlag(QGraphicsPixmapItem::ItemIsMovable); // for dragging the element
    setFlag(ItemIsSelectable); // selecting the element
    setFlag(ItemSendsGeometryChanges); // calls itemChange function
    setFlag(ItemIsFocusable); // to allow keyboard actions
}

void CircuitComponent::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    // deleting Qt default's border selection
    QStyleOptionGraphicsItem new_option(*option);
    new_option.state &= ~QStyle::State_Selected;

    QGraphicsPixmapItem::paint(painter, &new_option, widget);

    if (isSelected()) {
        QPen pen(Qt::red);
        pen.setWidth(2);
        // pen.setStyle(Qt::DashDotDotLine);
        // pen.setStyle(Qt::DashLine);
        pen.setStyle(Qt::DotLine);

        painter->setPen(pen);
        // painter->drawRect(boundingRect());
        painter->drawRoundedRect(boundingRect(),8,8);
    }
}

QVariant CircuitComponent::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionChange && scene()) {
        QPointF point = value.toPointF();

        int gridsize = 25;

        qreal x = round(point.x()/gridsize)*gridsize;
        qreal y = round(point.y()/gridsize)*gridsize;

        return QPointF(x,y);
    }
    return QGraphicsPixmapItem::itemChange(change,value);
}

void CircuitComponent::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete) { // deleting one element which is selected
        delete this;
        return;
    }
    if (event->key() == Qt::Key_R) { // rotating
        this->setRotation(this->rotation() + 90);
    }
    else
        QGraphicsPixmapItem::keyPressEvent(event);
}