#include "mainwindow.h"
#include <QIntValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // تنظیم عنوان و ابعاد پنجره اصلی
    setWindowTitle("Proteus Application");
    resize(600, 600);

    // ساخت و تنظیم منوها
    createMenus();
    createCenterWidgets(); //ساخت دکمه های وسط صفحه
}

MainWindow::~MainWindow() {}

void MainWindow::createMenus()
{
    //ساخت گزینه های داخل منو
    newAction = new QAction(tr("&New file"), this);
    newAction->setShortcut(QKeySequence::New);

    openAction = new QAction(tr("&Open file"), this);
    openAction->setShortcut(QKeySequence::Open);

    exitAction = new QAction(tr("&Exit"), this);

    aboutAction = new QAction(tr("&About proteus"), this);

    //استفاده از تابع کانکت برای اجرای تابع مورد نظر بعد از هر کلیک
    connect(newAction, &QAction::triggered, this, &MainWindow::onNewFileTriggered);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpenFileTriggered);
    connect(exitAction, &QAction::triggered, this, &MainWindow::onExitTriggered);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAboutTriggered);

    //اضافه کردن زیر مجموعه های هر گزینه در منو اصلی
    fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addSeparator(); // خط جداکننده
    fileMenu->addAction(exitAction);


    helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(aboutAction);
}



void MainWindow::createCenterWidgets() // تابع برای تعریف گزینه های روی صفحه اصلی
{
    //اول باید با استفاده این کتابخونه یک فضا در صفحه اصلی برای دکمه های خواسته بسازیم
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // ساخت دکمه‌ها
    centerNewButton = new QPushButton("New File", this);
    centerOpenButton = new QPushButton("Open File", this);
    centerAboutButton = new QPushButton("About", this);
    centerSettingButton = new QPushButton("Setting", this);
    centerExitButton = new QPushButton("Exit", this);

    // تنظیم ابعاد دکمه‌ها
    centerNewButton->setMinimumSize(200, 50);
    centerOpenButton->setMinimumSize(200, 50);
    centerAboutButton->setMinimumSize(200, 50);
    centerSettingButton->setMinimumSize(200, 50);
    centerExitButton->setMinimumSize(200, 50);

    // مختصات‌دهی دستی و ثابت بر حسب پیکسل
    centerNewButton->move(20,300);   // مختصات دکمه اول
    centerOpenButton->move(230,300); // مختصات دکمه دوم
    centerSettingButton->move(230,350);
    centerExitButton->move(130,400);
    centerAboutButton->move(20, 350);

    //اتصال دکمه های وسط صفحه اصلی به اسلات ها
    connect(centerNewButton, &QPushButton::clicked, this, &MainWindow::onNewFileTriggered);
    connect(centerOpenButton, &QPushButton::clicked, this, &MainWindow::onOpenFileTriggered);
    connect(centerAboutButton, &QPushButton::clicked, this, &MainWindow::onAboutTriggered);
    connect(centerExitButton, &QPushButton::clicked, this, &MainWindow::onExitTriggered);
    connect(centerSettingButton, &QPushButton::clicked, this, &MainWindow::onSettingTriggered);

    //ساخت مستطیل داخل صفحه اصلی برای بخش پروژه های اخیر
    recentProjectsList = new QListWidget(this);

    //چند ایتم برای داخل مستطیل که بعدا اونا رو پویا میکنم
    recentProjectsList->addItem("project1");
    recentProjectsList->addItem("Test");
    recentProjectsList->addItem("project2");
    recentProjectsList->setGeometry(600, 250, 600, 300); //مختصات و ابعاد مستطیل

    //  چیدمان افقی برای قرارگیری دکمه‌ها کنار هم
    //QHBoxLayout *buttonLayout = new QHBoxLayout();
    //buttonLayout->addStretch(); // ایجاد فاصله از چپ
    //buttonLayout->addWidget(centerNewButton);
    //buttonLayout->addWidget(centerOpenButton);
    //buttonLayout->addStretch(); // ایجاد فاصله از راست

    //  چیدمان عمودی برای آوردن دکمه‌ها به وسط صفحه
    //QVBoxLayout *mainCenterLayout = new QVBoxLayout(centralWidget);
    //mainCenterLayout->addStretch(); // فاصله از بالا
    //mainCenterLayout->addLayout(buttonLayout);
    //mainCenterLayout->addStretch(); // فاصله از پایین
    //buttonLayout->addStretch(); // برای اینکه دکمه ها در سمت راست باشند
}

//عملکرد گزینه ها

void MainWindow::onNewFileTriggered()
{
    SimulationSize dialog(this);

    //باز کردن پنجره برای وارد کردن ابعاد بوم
    if (dialog.exec() == QDialog::Accepted) {
        int w = dialog.getWidth();
        int h = dialog.getHeight();

        QString message = QString("ابعاد دریافت شد:\nعرض: %1\nطول: %2").arg(w).arg(h);
        QMessageBox::information(this, "تنظیمات شبیه سازی", message);
    }
}

void MainWindow::onOpenFileTriggered()
{
  QMessageBox::information(this, " ", "گزینه Open file انتخاب شد.");
}

void MainWindow::onExitTriggered()
{
    // بستن برنامه
    close();
}

void MainWindow::onAboutTriggered()
{
    QMessageBox::information(this,"  ", "گزینه about proteus انتخاب شد.");
}

void MainWindow::onSettingTriggered()
{
    QMessageBox::information(this, " ", "گزینه Setting انتخاب شد.");
}







SimulationSize::SimulationSize(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("تنظیم ابعاد صفحه شبیه سازی");
    setFixedSize(300, 150); //اندازه پنجره باز شده برای گرفتن ابعاد بوم

    //ساختن باکس هایی برای وارد کردن طول و عرض
    widthInput = new QLineEdit(this);
    heightInput = new QLineEdit(this);

    // محدود کردن ورودی‌ها
    QIntValidator *validator = new QIntValidator(1, 5000, this);
    widthInput->setValidator(validator);
    heightInput->setValidator(validator);

    // پیش‌فرض قرار دادن برخی مقادیر به اندازه برگه A4 طبق دستورکار
    widthInput->setText("794");
    heightInput->setText("1123");

    //ساخت دکمه ها
    okButton = new QPushButton("تایید", this);
    cancelButton = new QPushButton("لغو", this);

    // افقی برای فیلد عرض
    QHBoxLayout *widthLayout = new QHBoxLayout();
    widthLayout->addWidget(new QLabel(":عرض (Width)"));
    widthLayout->addWidget(widthInput);

    // چیدمان افقی برای فیلد طول
    QHBoxLayout *heightLayout = new QHBoxLayout();
    heightLayout->addWidget(new QLabel(":طول (Height)"));
    heightLayout->addWidget(heightInput);

    // چیدمان افقی برای دکمه‌ها
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);

    // چیدمان عمودی اصلی پنجره
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(widthLayout);
    mainLayout->addLayout(heightLayout);
    mainLayout->addLayout(buttonLayout);

    // استفاده از تابع کانکت برای بستن پنجره
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

// در اینجا ورودی هایی که کاربر برای ابعاد بوم وارد کرده را به عنوان رشته گرفته و به اینت تبدیل میکند
int SimulationSize::getWidth() const {
    return widthInput->text().toInt();
}

int SimulationSize::getHeight() const {
    return heightInput->text().toInt();
}