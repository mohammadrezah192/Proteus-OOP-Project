#include "SchematicView.h"

#include <iostream>
#include <QWheelEvent>
#include <QKeyEvent>
#include <QApplication>
#include <QDebug>
#include <QMouseEvent>
#include <QGraphicsSceneMouseEvent>
#include <QScrollBar>
#include <QStatusBar>
#include <QLabel>
#include <QToolTip>

using namespace std;

SchematicView::SchematicView(QWidget *parent) : QGraphicsView(parent)
{
    zoomFactor = 1.1;
    currentZoom = 1.0;
    isPanning = false;
    setMouseTracking(true); // when mouse is moving --> defining cursor position

    // pencil shape for cursor
    QPixmap cursorPixmap(":/resources/pencilf.png");
    cursorPixmap = cursorPixmap.scaled(32,32,Qt::KeepAspectRatio,Qt::SmoothTransformation);
    QCursor pencilCursor(cursorPixmap,2,30);
    setCursor(pencilCursor);
}

void SchematicView::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) { // ctrl + scroll to zoom in/out
        // qDebug() << "Ctrl + scroll" << Qt::endl;
        if (event->angleDelta().y() > 0) {
            if (currentZoom < 5.0) { // max zoom will be 500%
                scale(zoomFactor,zoomFactor);
                currentZoom *= zoomFactor;
            }

            else { // I must show this message in a new opened window not in terminal
                // qDebug() << "Maximum zoom is 500% !!" << Qt::endl;
                QToolTip::showText(event->globalPosition().toPoint(),"Maximum zoom is 500%");
                return;
            }
        }

        else {
            if (currentZoom > 0.2) { // min zoom = 20%
                scale(1.0/zoomFactor, 1.0/zoomFactor);
                currentZoom /= zoomFactor;
            }

            else { // I must show this message in a new opened window not in terminal
                // qDebug() << "Minimum zoom is 20% !!" << Qt::endl;
                QToolTip::showText(event->globalPosition().toPoint(),"Minimum zoom is 20%");
                return;
            }
        }

        // qDebug() << "Zoom =" << qRound(currentZoom * 100);
        emit zoomChanging(int(currentZoom * 100));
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
    emit zoomChanging(100);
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
    // mouse move event
    QPointF scenePosition = mapToScene(event->pos());
    emit cursorPositionChanging(scenePosition);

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
