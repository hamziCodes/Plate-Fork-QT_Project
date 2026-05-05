#include "add_recipe.h"
#include "ui_add_recipe.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

add_recipe::add_recipe(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::add_recipe)
{
    ui->setupUi(this);
}

add_recipe::~add_recipe()
{
    delete ui;
}

int add_recipe::getLastRecipeIndex()
{
    QFile file("D:\\OL LAPTOP\\PROJECT\\with files (sorry dawwg)\\Recipe_files\\recipes.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Error opening file!";
        return -1; // Return an error value indicating failure
    }

    QTextStream in(&file);
    QString line;
    int lastIndex = 0;

    while (!in.atEnd())
    {
        line = in.readLine();
        if (line.startsWith("Recipe:"))
        {
            QStringList parts = line.split(" ");
            if (parts.size() >= 2)
            {
                bool ok;
                int currentIndex = parts[1].toInt(&ok);
                if (ok && currentIndex > lastIndex)
                {
                    lastIndex = currentIndex;
                }
            }
        }
    }

    file.close();
    qDebug() << "lastIndex = " << lastIndex;
    return lastIndex;
}

void add_recipe::append_recipe(const QString& filePath, const QString& newData)
{
   // QString filePath = "C:/Project Qt/Recipe_files/recipes_testappend.txt";
    qDebug() << "filePath: " << filePath;
    QFile file(filePath);

    if (file.open(QIODevice::Append | QIODevice::Text))
    {
        QTextStream out(&file);
        out << newData << "\n"; // Append new data with a newline

        file.close();
        qDebug() << "Data appended successfully!";
    }
    else
    {

        // Handle error if unable to open the file
        qDebug() << "Could not open the file for appending.";
    }


}


void add_recipe::on_pushButton_clicked()
{

    QString recipeName = ui->recipe_name->text();
    QString description = ui->recipe_description->toPlainText();
    QString cookTime = ui->cook_time->text();
    QString preparationTime = ui->prep_time->text();
    QString timerTime = ui->timer_time->text();
    QString recipeIngredients = ui->recipe_ingredients->toPlainText();
    QString recipeInstructions = ui->recipe_instructions->toPlainText();

    QString RecipeContent = "Recipe: " + QString::number(getLastRecipeIndex()+1) /*int to string*/ + " -> " + recipeName + "\n"
                                                                                      "Name of Recipe: " + recipeName + "\n"
                                           "Description: " + description + "\n"
                                            "Cook Time: " + cookTime + "\n"
                                         "Preparation Time: " + preparationTime + "\n"
                                                "cook_time: " + timerTime + "\n"
                                          "Ingredients: \n" + recipeIngredients + "\ningredients_end \n"
                                                  "\nInstructions: \n" + recipeInstructions + "\n\n";

    //QString filePath = "C:/Project Qt/Recipe_files/recipes_testappend.txt";
    QString filePath = "D:\\OL LAPTOP\\PROJECT\\with files (sorry dawwg)\\Recipe_files\\recipes.txt";


    append_recipe (filePath, RecipeContent);
    this->close();
}

