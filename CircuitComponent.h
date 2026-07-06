#ifndef CIRCUITCOMPONENT_H
#define CIRCUITCOMPONENT_H

#include <QGraphicsPixmapItem>
#include <QStyleOptionGraphicsItem>

class CircuitComponent : public QGraphicsPixmapItem{
public:
    explicit CircuitComponent(const QPixmap &pixmap);

    // red border appears when user select
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    // limit movement will define in itemChange func
    QVariant itemChange(GraphicsItemChange change,const QVariant &value) override;

    // key events
    void keyPressEvent(QKeyEvent *event) override;

    // mouse events
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif
