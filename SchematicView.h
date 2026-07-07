#ifndef SCHEMATICVIEW_H
#define SCHEMATICVIEW_H

#include <QGraphicsView>
#include <QStatusBar>
#include <QLabel>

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
    double zoomFactor; // step zoom (+/- 10%)
    double currentZoom; // this is current zoom percentage to show user

    bool isPanning;
    QPoint lastMousePosition;

signals:
    void zoomChanging(int percent); // does not need to implement because it will do automatically

    void cursorPositionChanging(const QPointF &position); // does not need to implement because it will do automatically
};

#endif // SCHEMATICVIEW_H
