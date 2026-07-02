#ifndef SCHEMATICSCENE_H
#define SCHEMATICSCENE_H

#include <QGraphicsScene>

class SchematicScene : public QGraphicsScene{
    Q_OBJECT
public:
    explicit SchematicScene(QObject *parent = nullptr);

    void drawBackground(QPainter *painter,const QRectF &rect) override;

    void keyPressEvent(QKeyEvent *event) override;
};

#endif
