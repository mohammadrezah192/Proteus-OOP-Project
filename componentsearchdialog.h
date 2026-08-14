#ifndef COMPONENTSEARCHDIALOG_H
#define COMPONENTSEARCHDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QListWidget>
#include <QVBoxLayout>
#include <QLabel>
//#include <QHBoxLayout>
//#include <QSpinBox>
//#include <QDoubleSpinBox>
//#include <QPushButton>
//#include <QMap>

//struct ComponentData {
//    QString name;
//    QString svgPath;
//    double defaultValue;
//    QString unit;
//};


class ComponentSearchDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ComponentSearchDialog(QWidget *parent = nullptr);
    // متدی برای گرفتن نام قطعه انتخاب‌شده توسط کاربر
    QString getSelectedComponent() const;
    //double getComponentValue() const;

private slots:
    void filterComponents(const QString &text);
    void onItemDoubleClicked(QListWidgetItem *item);
   // void onItemClicked(QListWidgetItem *item);
    //void onSelectClicked();

private:
    QLineEdit *searchEdit;
    QListWidget *componentList;

    // ویجت‌های پنل مشخصات و پیش‌نمایش سمت راست
   // QLabel *previewImageLabel;
   // QLabel *previewTitleLabel;
   // QDoubleSpinBox *valueSpinBox; // ورودی قابل تنظیم برای مقدار المان (مثلاً اهم)
   // QLabel *unitLabel;
   // QPushButton *selectButton;

    QString selectedComponent;
   // double selectedValue;
   // QMap<QString, ComponentData> componentMap;

    void setupUI();
    void populateComponents();
};

#endif