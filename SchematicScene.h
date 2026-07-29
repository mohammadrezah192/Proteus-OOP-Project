#ifndef SCHEMATICSCENE_H
#define SCHEMATICSCENE_H

#include <QGraphicsScene>

#include "WireManager.h"

class SchematicScene : public QGraphicsScene{
    Q_OBJECT
public:
    SchematicScene(QObject *parent = nullptr);

    void drawBackground(QPainter *painter,const QRectF &rect) override;

    void keyPressEvent(QKeyEvent *event) override;

    WireManager* getWireManager();

    // for wiring, when user press a pin, wiring starts
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    WireManager *wireManager;
};

#endif
