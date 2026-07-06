#ifndef SCHEMATICVIEW_H
#define SCHEMATICVIEW_H

#include <QGraphicsView>

class SchematicView : public QGraphicsView{
    Q_OBJECT
public:
    SchematicView(QWidget *parent = nullptr);

    void wheelEvent(QWheelEvent *event) override; // override it from QGraphicsView for mouse scrolling

    void resetZoom(); // back to default zoom 100%

    void keyPressEvent(QKeyEvent *event) override; // for keyboard events

    void mousePressEvent(QMouseEvent *event) override;

    void mouseMoveEvent(QMouseEvent *event) override;

    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    double currentZoom; // this is current zoom percentage to show user

    bool isPanning;
    QPoint lastMousePosition;
};

#endif // SCHEMATICVIEW_H
