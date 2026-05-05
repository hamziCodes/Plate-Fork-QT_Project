#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();

    //function to load and display recipe information
    void loadAndDisplayRecipeInfo();

private slots:

    void on_stock_clicked();

    void on_recipe_clicked();

private:
    Ui::Dialog *ui;
};

#endif // DIALOG_H
