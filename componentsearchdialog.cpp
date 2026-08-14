#include "ComponentSearchDialog.h"
ComponentSearchDialog::ComponentSearchDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUI();
    populateComponents();
}
void ComponentSearchDialog::setupUI()
{
    setWindowTitle("Component Library");
    resize(400, 480);
    setStyleSheet(
        "QDialog { "
        "   background-color: rgba(255, 255, 255, 1.0); "
        "}"
        // عنوان بالای صفحه
        "QLabel { "
        "   color: rgba(15, 23, 42, 1.0); "
        "   font-weight: bold; "
        "   font-size: 14px; "
        "}"
        // کادر سرچ
        "QLineEdit { "
        "   padding: 8px 12px; "
        "   border: 1px solid rgba(203, 213, 225, 1.0); "
        "   border-radius: 6px; "
        "   font-size: 14px; "
        "   color: rgba(30, 41, 59, 1.0); " // متن تایپ‌شده
        "   outline: none; "
        "   background-color: rgba(255, 255, 255, 1.0); "
        "}"
        "QLineEdit::placeholder { "
        "   color: rgba(148, 163, 184, 1.0); "// متن داخل سرچ باکس
        "}"
        "QLineEdit:focus { "
        "   border: 2px solid rgba(154, 197, 255, 0.8); "  //کادر دور سرچ باکس
        "}"
        //لیست المان ها
        "QListWidget { "
        "   border: 1px solid rgba(226, 232, 240, 1.0); "
        "   border-radius: 8px; "
        "   padding: 5px; "
        "   background-color: rgba(248, 250, 252, 0.85); "// پس‌زمینه لیست
        "   outline: none; "
        "}"
        // آیتم های درون لیست
        "QListWidget::item { "
        "   padding: 10px; "
        "   border-radius: 6px; "
        "   margin-bottom: 2px; "
        "   color: rgba(51, 65, 85, 1.0); "  // متن عادی المان ها
        "   outline: none; "
        "}"
        "QListWidget::item:hover { "
        "   background-color: rgba(224, 242, 254, 0.7); " // پس‌زمینه هنگام رفتن موس
        "   color: rgba(3, 105, 161, 1.0); "
        "}"
        "QListWidget::item:selected { "
        "   background-color: rgba(193, 214, 255, 0.8); "  // پس‌زمینه آیتم انتخاب شده
        "   color: rgba(0, 51, 150, 0.8); "            // متن سفید خالص برای آیتم انتخاب‌شده
        "}"
        );
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    QLabel *titleLabel = new QLabel("search here :", this);
    titleLabel->setStyleSheet("font-weight: bold; color: #18181b;");
    layout->addWidget(titleLabel);
    // نوار جستجو
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("type");
    layout->addWidget(searchEdit);
    // لیست نمایش قطعات
    componentList = new QListWidget(this);
    layout->addWidget(componentList);
    // اتصال سیگنال‌ها
    connect(searchEdit, &QLineEdit::textChanged, this, &ComponentSearchDialog::filterComponents);
    connect(componentList, &QListWidget::itemDoubleClicked, this, &ComponentSearchDialog::onItemDoubleClicked);
}
void ComponentSearchDialog::populateComponents()
{
    // لیست تمام المان‌های مداری شما
    QStringList components = {
        "Resistor",
        "Capacitor",
        "Inductor",
        "DC Voltage Source",
        "AC Voltage Source",
        "DC Current Source",
        "Ground",
        "Diode",
        "LED",
        "Op-Amp",
        "NPN Transistor",
        "PNP Transistor",
        "Switch"
    };
    componentList->addItems(components);
}
void ComponentSearchDialog::filterComponents(const QString &text)
{
    // فیلتر کردن هوشمند لیست بر اساس متن تایپ‌شده
    for (int i = 0; i < componentList->count(); ++i) {
        QListWidgetItem *item = componentList->item(i);
        bool matches = item->text().contains(text, Qt::CaseInsensitive);
        item->setHidden(!matches);
    }
}
void ComponentSearchDialog::onItemDoubleClicked(QListWidgetItem *item)
{
    selectedComponent = item->text();
    accept(); // بستن پنجره با پاسخ موفق (QDialog::Accepted)
}
QString ComponentSearchDialog::getSelectedComponent() const
{
    return selectedComponent;
}