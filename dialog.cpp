#include "dialog.h"
#include "ui_dialog.h"
#include "recipe.h"
#include "stock_shahzaib.h"


Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::on_stock_clicked()
{
    stock_shahzaib stock;
    stock.setModal(true);
    stock.exec();
}



void Dialog::on_recipe_clicked()
{
    Recipe recipe;
    recipe.setModal(true);
    recipe.exec();
}


