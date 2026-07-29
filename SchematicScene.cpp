#include "SchematicScene.h"
#include "WireManager.h"

#include <iostream>
#include <QPainter>
#include <cmath>
#include <qgraphicsitem.h>
#include <QKeyEvent>
#include <QGraphicsSceneMouseEvent>

using namespace std;

SchematicScene::SchematicScene(QObject *parent) : QGraphicsScene(parent)
{
    wireManager = new WireManager(this);
}

void SchematicScene::drawBackground(QPainter *painter,const QRectF &window)
{
    painter->fillRect(window, Qt::white); // here I chose the background white

    const int gridSize = 25; // here I defined the size of grid pattern
    QPen pen(QColor(220,220,220)); // setting the color of grid lines
    painter->setPen(pen);

    int left = floor(window.left());
    int right = ceil(window.right());
    int top = floor(window.top());
    int bottom = ceil(window.bottom());

    int firstLeft = left - (left % gridSize);
    int firstTop = top - (top % gridSize);

    // drawing the grid lines
    for (int x = firstLeft; x <= right; x += gridSize)
        painter->drawLine(x,top,x,bottom);

    for (int y = firstTop; y <= bottom; y += gridSize)
        painter->drawLine(left,y,right,y);

    // defining axis for origin
    QPen axisPen(Qt::darkGray);
    axisPen.setWidth(2);
    painter->setPen(axisPen);

    painter->drawLine(-25, 0, 25, 0);
    painter->drawLine(0, 25, 0, -25);

    // drawing a small filled circle at the origin to show user the origin
    painter->setBrush(Qt::darkGray);
    painter->drawEllipse(QPointF(0,0), 5, 5);
}

void SchematicScene::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete) { // deleting a set of elements which are selected
        QList<QGraphicsItem*> items = selectedItems();
        for (int i = 0; i < items.size(); i++) {
            delete items[i];
        }
        return;
    }

    QGraphicsScene::keyPressEvent(event);
}

WireManager* SchematicScene::getWireManager()
{
    return wireManager;
}

void SchematicScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (wireManager) // while user is drawing a wire, continuously update its temporary endpoint
        wireManager->mouseMoved(event->scenePos());

    QGraphicsScene::mouseMoveEvent(event);
}

void SchematicScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if(event->button() == Qt::RightButton) { // right click cancels wiring
        wireManager->cancelWire();

        event->accept(); // means the event was handled and doesn't need process any more

        return;
    }

    else if (event->button() == Qt::LeftButton && wireManager->isDrawing()) { // when user wants to create a corner while wiring
        QList<QGraphicsItem*> clickedItems = items(event->scenePos());

        bool wireFound = false;

        for (QGraphicsItem *item : clickedItems) { // finding a wire, in order to create corner or junction
            if (dynamic_cast<Wire*>(item)) {
                wireFound = true;
                break;
            }
        }

        if (wireFound)
            wireManager->wireClicked(event->scenePos());
        else
            wireManager->leftClick_corner(event->scenePos());
    }

    QGraphicsScene::mousePressEvent(event);
}
