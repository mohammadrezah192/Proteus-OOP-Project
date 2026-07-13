#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include <QDialog>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QListWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT// این برای خود برنامه کیوت است و میگوید این کلاس قرار است از ویژگی های پیشرفته استفاده کند

public://تعریف کانستراکتور و دیستراکتور
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // تابع‌هایی که هنگام کلیک روی گزینه‌ها اجرا می‌شوند
    void onNewFileTriggered();
    void onOpenFileTriggered();
    void onExitTriggered();
    void onAboutTriggered();
    void onSettingTriggered();

private:
    // تعریف منو
    QMenu *fileMenu;
    QMenu *helpMenu;

     // تعریف کزینه های منو
    QAction *newAction;
    QAction *openAction;
    QAction *exitAction;
    QAction *aboutAction;

    //تعریف گزینه های روی خود صفحه برنامه
    QPushButton *centerNewButton;
    QPushButton *centerOpenButton;
    QPushButton *centerAboutButton;
    QPushButton *centerSettingButton;
    QPushButton *centerExitButton;

    QListWidget *recentProjectsList;

    void createMenus(); // تابع کمکی برای ساخت منو
    void createCenterWidgets(); //تابع برای چیدمان دکمه های منو در صفحه اصلی
};

class SimulationSize : public QDialog
{
    Q_OBJECT

public:
    SimulationSize(QWidget *parent = nullptr);
    int getWidth() const;
    int getHeight() const;

private:
    QLineEdit *widthInput;
    QLineEdit *heightInput;
    QPushButton *okButton;
    QPushButton *cancelButton;
};
#endif // MAINWINDOW_H