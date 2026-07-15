#ifndef SIMULATIONMENU_H
#define SIMULATIONMENU_H

#include <QWidget>
#include <QToolBar>
#include <QAction>
#include <QVBoxLayout>

class simulationmenu : public QWidget
{
    Q_OBJECT

public:
    explicit simulationmenu(QWidget *parent = nullptr);
    ~simulationmenu();

     //برای اینکه بعدا صفحه شبیه سازی شطرنجی رو بهش اضافه کنم
     void setGridWidget(QWidget *gridWidget);

signals:
    // سیگنالی برای زمانی که کاربر خواست به صفحه اصلی برگردد
    void backToHome();

private:
    QToolBar *simToolBar;        //منوی ابزار بالایی
    QVBoxLayout *mainLayout;     // چیدمان اصلی این صفحه
    QWidget *currentGridWidget;  // اشاره‌گر به ویجت شطرنجی

    void createToolBar();
};
#endif // SIMULATIONMENU_H
