#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStatusBar>
#include <QLabel>

// headers
class SchematicScene;
class SchematicView;
class CircuitComponent;
class QLabel; // for status bar

class MainWindow : public QMainWindow{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);

private:
    SchematicScene *scene;
    SchematicView *view;

    QLabel *zoomLabel; // for status bar
    QLabel *cursorPositionLabel; // for status bar

    void addElement(CircuitComponent *componenet, QPointF position);
    void status_bar();

private slots:
    void updateZoomLabel(int percent);
    void updateCursorPosition(const QPointF &position);
};

#endif // MAINWINDOW_H
