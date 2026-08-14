#include "simulationmenu.h"
#include "ComponentSearchDialog.h"
#include <QLabel>
#include <QIcon>

simulationmenu::simulationmenu(QWidget *parent)
    : QWidget(parent), currentGridWidget(nullptr)
{
    this->setStyleSheet(
    "simulationmenu { background-color: rgba(255, 255, 255, 1.0); }"
    );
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
        "   background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop: 0.0 rgba(202, 204, 255, 0.8), "
        "       stop: 0.001 rgba(220, 221, 255, 0.8), "
        "       stop: 0.5 rgba(229, 230, 255, 0.8), "
        "       stop: 0.999 rgba(220, 221, 255, 0.8), "
        "       stop: 1.0 rgba(202, 204, 255, 0.8)); "
        "   border: none; "
        "   padding: 6px; "
        "   spacing: 12px; "
        "}"
        "QToolButton { "
        "   background-color: qradialgradient(cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, "
        "       stop: 0.0 rgba(255, 255, 255, 0.8), "
        "       stop: 0.8 rgba(213, 231, 255, 0.8), "
        "       stop: 1.0 rgba(185, 215, 255, 0.8)); "
        "   border: none; "
        "   padding: 8px 12px; "
        "}"
        "QToolButton:hover { "
        "   background-color: rgba(154, 197, 255, 0.8); "
        "}"
        );

    simToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    QAction *backAction = new QAction(QIcon(":/icons/h.svg"), "Home", this);
    QAction *runAction = new QAction(QIcon(":/icons/play.svg"), "Run", this);
    QAction *stopAction = new QAction(QIcon(":/icons/stop.svg"), "Stop", this);
    QAction *zoominAction = new QAction(QIcon(":/icons/zoomin.svg"), "Zoom in", this);
    QAction *zoomoutAction = new QAction(QIcon(":/icons/zoomout.svg"), "Zoom out", this);
    QAction *zoomResetAction = new QAction(QIcon(":/icons/100zoom.svg"), "100% zoom", this);
    QAction *resistanceAction = new QAction(QIcon(":/icons/resistance.svg"), "Resistance", this);
    QAction *groundAction = new QAction(QIcon(":/icons/ground.svg"), "Ground", this);
    QAction *capacitorAction = new QAction(QIcon(":/icons/capacitor.svg"), "capacitor", this);
    QAction *libraryAction = new QAction(QIcon(":/icons/library.svg"), "Component Library", this);
    QAction *voltmeterAction = new QAction(QIcon(":/icons/voltmeter.svg"), "voltge", this);
    simToolBar->setIconSize(QSize(24, 24));


    simToolBar->addAction(backAction);
    simToolBar->addSeparator();
    simToolBar->addAction(runAction);
    simToolBar->addAction(stopAction);
    simToolBar->addSeparator();
    simToolBar->addAction(zoominAction);
    simToolBar->addAction(zoomoutAction);
    simToolBar->addAction(zoomResetAction);
    simToolBar->addSeparator();
    simToolBar->addAction(resistanceAction);
    simToolBar->addAction(groundAction);
    simToolBar->addAction(capacitorAction);
    simToolBar->addAction(voltmeterAction);
    simToolBar->addSeparator();
    simToolBar->addAction(libraryAction);


    // اتصال کلیک دکمه به باز شدن پنجره جستجو
    connect(libraryAction, &QAction::triggered, this, [this]() {
        ComponentSearchDialog dialog(this);

        // اگر کاربر روی قطعه‌ای دوبار کلیک کرد یا آن را انتخاب نمود
        if (dialog.exec() == QDialog::Accepted) {
            QString chosen = dialog.getSelectedComponent();

            // اینجا قطعه انتخاب شده روی صفحه/بوم شطرنجی اضافه می‌شود
            // مثلاً: scene->addComponent(chosen);
        }
    });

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
        mainLayout->addWidget(currentGridWidget);
    }
}