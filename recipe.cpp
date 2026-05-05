#include "recipe.h"
#include "ui_recipe.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include "cook_timer.h"
#include "add_recipe.h"
#include "QMessageBox"

void loadAndDisplayRecipeInfo(Ui::Recipe *ui)
{
    QString filePath = "D:/OL LAPTOP/PROJECT/with files (sorry dawwg)/Recipe_files/recipes.txt"; // Adjust your file path accordingly

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Could not open file";
        return;
    }

    QTextStream in(&file);

    ui->listWidget->clear(); // Clear the list widget before adding new items (if needed)

    QStringList currentRecipeContent; // To store content for each recipe
    bool newRecipe = false;
    QString currentRecipeName;

    while (!in.atEnd()) //runs until end of file
    {
        QString line = in.readLine().trimmed();
        //.readline reads a line from the file
        //.mid is used to extract the things after the specified index
        //.trimmed removes leading and trailing whitespaces(blanks)

        if (line.startsWith("Recipe:"))
        {
            newRecipe = true;
            if (!currentRecipeContent.isEmpty())
            {
                // Create a new item in the list widget for each recipe
                QListWidgetItem *item = new QListWidgetItem(currentRecipeName);
                ui->listWidget->addItem(item);
                QVariant recipeData;
                recipeData.setValue(currentRecipeContent);
                item->setData(Qt::UserRole, recipeData); // Store recipe content as data
                currentRecipeContent.clear(); // Clear content for the next recipe
            }
            currentRecipeName = line; // Store the current recipe name
        }
        else
        {
            if (newRecipe)
            {
                currentRecipeContent.append(line); // Append lines to the current recipe content
            }
        }
    }

    // Add the last recipe after the loop ends
    if (!currentRecipeContent.isEmpty())
    {
        QListWidgetItem *item = new QListWidgetItem(currentRecipeName);
        ui->listWidget->addItem(item);
        QVariant recipeData;
        recipeData.setValue(currentRecipeContent);
        item->setData(Qt::UserRole, recipeData);
    }

    file.close();

    // Connect a slot to handle item selection in the list widget to display recipe details
        QObject::connect(ui->listWidget, &QListWidget::itemClicked, [=](QListWidgetItem *item) {
        QVariant data = item->data(Qt::UserRole);
        QStringList recipeContent = data.value<QStringList>(); // Retrieve stored data for the clicked item

        // Extract different elements of the recipe and display them in your UI elements
        //page1
        if (recipeContent.size() >= 6) { // Make sure there are enough elements
            ui->recipeNameLabel->setText(recipeContent[0].mid(16).trimmed());
            ui->descriptionTextEdit->setText(recipeContent[1].mid(13).trimmed());
            ui->cookTimeLabel->setText(/*"Cook Time: " + */recipeContent[2].mid(10).trimmed());
            ui->preparationTimeLabel->setText(/*"Prep Time: " + */recipeContent[3].mid(18).trimmed());
            // Set ingredients and instructions in your respective QTextEdit elements
            //page2
            ui->cookTimeLabel_2->setText("Cook Time: " + recipeContent[2].mid(10).trimmed());
            ui->preparationTimeLabel_2->setText("Prep Time: " + recipeContent[3].mid(18).trimmed());


            // Combine all lines of ingredients into one string and display in ingredientsTextEdit
            QString allIngredients;
            QString check_ingredients = "Ingredients:";

            int ingredients_index = 4; //loop to find where instructions start
            while (check_ingredients != recipeContent[ingredients_index])
            {
                ingredients_index ++;
            }

            int endingredients_index = 4;
            QString check_endingredients = "ingredients_end";
            while (check_endingredients != recipeContent[endingredients_index])
            {
                endingredients_index ++;
            }

            for (int i = ingredients_index+1; i < endingredients_index; ++i)
            {
                allIngredients += recipeContent[i] + "\n";
            }

            ui->ingredientsTextEdit->setText(allIngredients);  //display in ui

            // Combine all lines of instructions into one string and display in instructionsTextEdit
            QString allInstructions;
            QString check_instructions = "Instructions:";

            int instruction_index = 4; //loop to find where instructions start
             while (check_instructions != recipeContent[instruction_index])
            {
                instruction_index ++;
            }

            for (int i = instruction_index+1; i < recipeContent.size(); ++i) {
                allInstructions += recipeContent[i] + "\n";
            }

            ui->instructionsTextEdit->setText(allInstructions); //displaying in ui

           // QString timetocook = "0 min";
            //int cooktime_index = 4;
            //QString check_cook_time = "cook_time:";
           // while (check_cook_time != recipeContent[cooktime_index])
            //{
            //    cooktime_index ++;
           // }

           // QString extracted_time = recipeContent[cooktime_index].mid(10).trimmed();
           //timetocook = extracted_time;
           // timetocook = recipeContent[4].mid(10).trimmed();
           // qDebug() << "Time to cook extracted from file: " << timetocook; //to check it the value is read
           // QString timertime = timetocook;
           // qDebug() << "assigned to new variable: " << timertime;
            //ui->recipeNameLabel->setText(recipeContent[0].mid(16).trimmed());
            //QString
        }

    });
}

Recipe::Recipe(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Recipe),
    CookTimer(nullptr) // Initialize cookTimer to nullptr
{
    ui->setupUi(this);
    // Call the function to load and display recipe information
    loadAndDisplayRecipeInfo(ui);
    CookTimer = new cook_timer(this); // Initialize cookTimer
}

Recipe::~Recipe()
{
    delete CookTimer; // Clean up cookTimer
    delete ui;
}

void Recipe::on_instructions_button_clicked()
{
    ui-> stackedWidget->setCurrentIndex(1);
}

void Recipe::on_pushButton_clicked()
{
    ui-> stackedWidget->setCurrentIndex(0);
}

void Recipe::on_cook_timer_clicked()
{
      if (CookTimer)
    {
    //cook_timer CookTimer; // Create an object of the cook_timer class
    //CookTimer->setModal(true);

        QVariant data = ui->listWidget->currentItem()->data(Qt::UserRole);
        QStringList recipeContent = data.value<QStringList>();

        if (recipeContent.size() >= 6)
        {
            // Extract and set timetocook here
            timetocook = recipeContent[4].mid(10).trimmed();
            //recipename_timer = recipeContent[0].mid(16).trimmed();
            name_timer = recipeContent[0].mid(16).trimmed();

    qDebug() << "Value of timetocook wen button clicked: " << timetocook; //check
    qDebug() << "Value of name_timer wen button clicked: " << name_timer; //check
     //CookTimer->startCookTimer(timetocook); // Call the function to start the timer
    CookTimer->startCookTimer(timetocook, name_timer); // Call the function to start the timer

        }

    }

}

void Recipe::on_add_recipe_clicked()
{
    add_recipe recipe_new;
    recipe_new.setModal(true);
    recipe_new.exec();
}


void Recipe::on_recipe_update_clicked()
{
    this->close();
    // Create a new instance of the Recipe dialog
    Recipe *newRecipeDialog = new Recipe();
    newRecipeDialog->setAttribute(Qt::WA_DeleteOnClose); // Ensure the dialog is deleted on close

    // Show the new dialog
    newRecipeDialog->exec();
}


void Recipe::on_searchButton_clicked()
{
    QString search_val = ui -> search_term ->text(); //saving input to a varible to check further

    if (!search_val.isEmpty())
    {
        //loop through the list widget t find value
        for (int i = 0; i < ui->listWidget ->count() /*no of items in list*/; ++i)
        {
            QListWidgetItem* item = ui->listWidget->item(i);
            if (item->text().contains(search_val, Qt::CaseInsensitive))
            {
                // If the item's text contains the search term, highlight or select the item
                item->setSelected(true); // Select the matching item
                item->setBackground(Qt::blue); // Change the background color
            }
            else
            {
                // If the item doesn't match, revert to the default background
                item->setSelected(false);
                //item->setBackground(Qt::black); // Change the background color back to default

            }

        }
        //QMessageBox::critical(this, "Error", "No Match found.");
    }
    else
    {
        // Clear the search term, show all recipes
        ui->listWidget->clearSelection();
        for (int i = 0; i < ui->listWidget->count(); ++i)
        {
            QListWidgetItem* item = ui->listWidget->item(i);
            item->setBackground(Qt::black); // Reset all items to default background color
        }
        QMessageBox::critical(this, "Error", "No value entered to search.");

    }
}

