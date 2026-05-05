#ifndef STOCK_SHAHZAIB_H
#define STOCK_SHAHZAIB_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>

QT_BEGIN_NAMESPACE
namespace Ui {class stock_shahzaib;}
QT_END_NAMESPACE

class stock_shahzaib : public QDialog
{
    Q_OBJECT

public:
    explicit stock_shahzaib(QWidget *parent = nullptr);
    ~stock_shahzaib();

private slots:
    void on_buttonAddNewItem_clicked();

    void on_buttonSave_clicked();

    void on_buttonSearch_clicked();

    void onEditButtonClicked(const QString &itemName);

    void updateDisplayedQuantity(const QString &itemName, int newQuantity);

    void displayStockItem(const QString &itemName, int quantity);

    void loadStockItems();

    void onSearchTextChanged();

private:
    Ui::stock_shahzaib *ui;
};

#endif // STOCK_SHAHZAIB_H
