#ifndef RECIPE_H
#define RECIPE_H

#include <QDialog>
#include "cook_timer.h"
#include <QListWidget>

namespace Ui {
class Recipe;
}

class Recipe : public QDialog
{
    Q_OBJECT

public:
    explicit Recipe(QWidget *parent = nullptr);
    ~Recipe();
    //QString timetocook;
    //QString timertime;


private slots:
    void on_instructions_button_clicked();

    void on_pushButton_clicked();

    void on_cook_timer_clicked();

    void on_add_recipe_clicked();

    void on_recipe_update_clicked();

    void on_searchButton_clicked();

private:
    Ui::Recipe *ui;

    // Declare cook_timer as a member variable
    cook_timer* CookTimer;
    // Declare cook_timer as a member variable
    QString timetocook;
    // Declare cook_timer as a member variable
    QString name_timer;
    // Declare cook_timer as a member variable
    QListWidget *listWidget;

};

#endif // RECIPE_H
