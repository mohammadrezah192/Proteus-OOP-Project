#include "simulationmenu.h"
#include <QLabel>
#include <QIcon>

simulationmenu::simulationmenu(QWidget *parent)
    : QWidget(parent), currentGridWidget(nullptr)
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 753);//موقعیت تول بار
    mainLayout->setSpacing(0);// فاصله بین تول بار بالا صفحه و صفحه شطرنجی

    createToolBar();
}

simulationmenu::~simulationmenu() {}

void simulationmenu::createToolBar()
{
    // رنگ و دیزاین تول بار
    simToolBar = new QToolBar(this);
    simToolBar->setStyleSheet(
        "QToolBar { "
        "   background-color: #eff6ff; "
        "   border-bottom: 1px solid #e4e4e7; "
        "   padding: 6px; "
        "   spacing: 12px; "
        "}"
        "QToolButton { "
        "   background-color: #06b6d4; "
        "   color: #18181b; "
        "   border-radius: 4px; "
        "   padding: 4px 8px; "
        "   font-weight: 500; "
        "}"
        "QToolButton:hover { "
        "   background-color: #fef08a; "
        "}"
        );
    simToolBar->setMovable(false);


    QAction *backAction = new QAction(QIcon(":/icons/new.png"), "Home", this);//نمایش ایکون کنار گزینه
    simToolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    QAction *runAction = new QAction("Run", this);
    QAction *stopAction = new QAction("Stop", this);
    QAction *zoomInAction = new QAction("+", this);
    QAction *zoomOutAction = new QAction("-", this);


    simToolBar->addAction(backAction);
    simToolBar->addSeparator();
    simToolBar->addAction(runAction);
    simToolBar->addAction(stopAction);
    simToolBar->addSeparator();
    simToolBar->addAction(zoomInAction);
    simToolBar->addAction(zoomOutAction);


    mainLayout->addWidget(simToolBar);

}

// تابع مربوط به قرار دادن صفحه شطرنجی
void simulationmenu::setGridWidget(QWidget *gridWidget)
{
    if (currentGridWidget) {
        mainLayout->removeWidget(currentGridWidget);
        currentGridWidget->deleteLater();
    }

    currentGridWidget = gridWidget;

    if (currentGridWidget) {
        // ویجت شطرنجی هم‌گروهی‌تان را درست زیر نوار ابزار شما سنجاق می‌کند
        mainLayout->addWidget(currentGridWidget);
    }
}