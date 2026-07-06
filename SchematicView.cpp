#include "SchematicView.h"

#include <QWheelEvent>
#include <QKeyEvent>
#include <QApplication>
#include <QDebug>
#include <QMouseEvent>
#include <QGraphicsSceneMouseEvent>
#include <QScrollBar>

using namespace std;

SchematicView::SchematicView(QWidget *parent) : QGraphicsView(parent)
{
    currentZoom = 1.0;
    isPanning = false;
}

void SchematicView::wheelEvent(QWheelEvent *event)
{
    if (QApplication::keyboardModifiers() && Qt::ControlModifier) { // ctrl + scroll to zoom in/out
        // qDebug() << "Ctrl + scroll" << Qt::endl;
        if (event->angleDelta().y() > 0) {
            if (currentZoom < 4.0) { // max zoom will be 400%
                scale(1.15,1.15);
                currentZoom *= 1.15;
            }
        }

        else {
            if (currentZoom > 0.2) { // min zoom = 20%
                scale(1.0/1.15, 1.0/1.15);
                currentZoom /= 1.15;
            }
        }
    }

    else { // normal scrolling
        // qDebug() << "normal scroll" << Qt::endl;
        QGraphicsView::wheelEvent(event);
    }
}

void SchematicView::resetZoom()
{
    resetTransform();
    currentZoom = 1.0;
}

void SchematicView::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_0 && event->modifiers() & Qt::ControlModifier) { // ctrl + 0 ==> reset zoom
        resetZoom();
        return;
    }
    QGraphicsView::keyPressEvent(event);
}

void SchematicView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton) {
        // qDebug() << "middle button is pressed" << Qt::endl;

        isPanning = true;
        lastMousePosition = event->pos(); // keeping last mouse position to defining the movement

        // setCursor(Qt::ClosedHandCursor); // changing the cursor shape
        QApplication::setOverrideCursor(Qt::ClosedHandCursor); // here I set cursor with highest proiority so as not to conflict with elements

        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void SchematicView::mouseMoveEvent(QMouseEvent *event)
{
    if (isPanning) { // means that now user wants to move around the scene
        // turning the position to QPoint type
        QPoint delta = event->pos() - lastMousePosition;

        // updating with respect to movements delta x and delta y
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());

        lastMousePosition = event->pos();

        return;
    }
    QGraphicsView::mouseMoveEvent(event);
}

void SchematicView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton) { // ispanning state gets back to normal
        // qDebug() << "middle button released" << Qt::endl;
        isPanning = false;

        // unsetCursor(); // releasing here
        QApplication::restoreOverrideCursor(); // here I gave it highest proiority

        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}