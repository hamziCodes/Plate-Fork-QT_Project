#ifndef ADD_RECIPE_H
#define ADD_RECIPE_H

#include <QDialog>

namespace Ui {
class add_recipe;
}

class add_recipe : public QDialog
{
    Q_OBJECT

public:
    explicit add_recipe(QWidget *parent = nullptr);
    ~add_recipe();

    int getLastRecipeIndex();
    void append_recipe(const QString& filePath, const QString& newData);

private slots:
    void on_pushButton_clicked();

private:
    Ui::add_recipe *ui;
};

#endif // ADD_RECIPE_H
