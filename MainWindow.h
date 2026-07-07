#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStatusBar>
#include <QLabel>

// headers
class SchematicScene;
class SchematicView;
class QLabel; // for status bar

class MainWindow : public QMainWindow{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);

    void addElement(const QString &resource, const QPointF &position);

private:
    SchematicScene *scene;
    SchematicView *view;

    QLabel *zoomLabel;
    QLabel *cursorPositionLabel;

    void status_bar();

private slots:
    void updateZoomLabel(int percent);

    void updateCursorPosition(const QPointF &position);
};

#endif // MAINWINDOW_H
