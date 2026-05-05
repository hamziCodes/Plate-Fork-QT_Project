#include "stock_shahzaib.h"
#include "ui_stock_shahzaib.h"
#include <QFile>
#include <QTextStream>
#include <QLabel>
#include <QPushButton>
#include <QInputDialog>
#include <QDir>
#include <QDebug>
#include <QMessageBox>

stock_shahzaib::stock_shahzaib(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::stock_shahzaib)
{
    ui->setupUi(this);
    // Connect save button to slot

    connect(ui->buttonSave, &QPushButton::clicked, this, &stock_shahzaib::on_buttonSave_clicked);

    // Connect add new item button to slot

    connect(ui->buttonAddNewItem, &QPushButton::clicked, this, &stock_shahzaib::on_buttonAddNewItem_clicked);

    // Connect search button to slot

    connect(ui->buttonSearch, &QPushButton::clicked, this, &stock_shahzaib::on_buttonSearch_clicked);

    // Load stock items from file

    loadStockItems();
}

stock_shahzaib::~stock_shahzaib()
{
    delete ui;
}

void stock_shahzaib::loadStockItems()
{
    QString fileName = "D:/OL LAPTOP/PROJECT/with files (sorry dawwg)/Stock_files/stock.txt";
    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "file not open to read";
        return;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(':');
        if (parts.size() == 2) {
            QString itemName = parts[0].trimmed();
            int quantity = parts[1].trimmed().toInt();

            // Display stock item

            displayStockItem(itemName, quantity);
        }
    }

    file.close();
}

void stock_shahzaib::displayStockItem(const QString &itemName, int quantity)
{
    QLabel *label = new QLabel(QString("%1: %2").arg(itemName).arg(quantity), this);
    label->setAlignment(Qt::AlignCenter);                                                // Center align the text
    QPushButton *editButton = new QPushButton("Edit", this);

    // Connect the edit button to a slot

    connect(editButton, &QPushButton::clicked, [this, itemName]() {
        onEditButtonClicked(itemName);
    });

    // Add the label and edit button to the layout

    ui->verticalLayout_2->addWidget(label);
    ui->verticalLayout_2->addWidget(editButton);
}

void stock_shahzaib::onEditButtonClicked(const QString &itemName)
{
    bool ok;
    int newQuantity = QInputDialog::getInt(this, "Edit Quantity", QString("Enter new quantity for %1:").arg(itemName),
                                           0, 0, 1000, 1, &ok);
    if (ok) {

        // Update the displayed quantity

        updateDisplayedQuantity(itemName, newQuantity);

        // Save the updated quantities to the file

        on_buttonSave_clicked();
    }
}

void stock_shahzaib::updateDisplayedQuantity(const QString &itemName, int newQuantity)
{
    // Go through labels and update the corresponding quantity in the text file

    for (int i = 0; i < ui->verticalLayout_2->count(); ++i) {
        if (QLabel *label = qobject_cast<QLabel*>(ui->verticalLayout_2->itemAt(i)->widget())) {
            QString labelText = label->text();
            if (labelText.startsWith(itemName)) {
                label->setText(QString("%1: %2").arg(itemName).arg(newQuantity));
                break;
            }
        }
    }
}

void stock_shahzaib::onSearchTextChanged()
{
    // Get the search term from the search bar

    QString searchTerm = ui->lineEditSearch->text().trimmed();

    // Check if the search term is empty

    if (searchTerm.isEmpty()) {
        QMessageBox::information(this, "No Value Entered", "Please enter a value in the search bar.");
        return;
    }

    bool matchFound = false;

    for (int i = 0; i < ui->verticalLayout_2->count(); ++i) {
        if (QLabel *label = qobject_cast<QLabel*>(ui->verticalLayout_2->itemAt(i)->widget())) {
            QString labelText = label->text().toLower();
            bool match = labelText.contains(searchTerm.toLower());
            label->setStyleSheet(match ? "color: red;" : "");                      // Highlight in red if there is a match

            if (match) {
                matchFound = true;

                // Scroll to the highlighted label

                ui->scrollArea->ensureWidgetVisible(label);
            }
        }
    }

    // Clear highlights when the search box is empty

    if (searchTerm.isEmpty()) {
        for (int i = 0; i < ui->verticalLayout_2->count(); ++i) {
            if (QLabel *label = qobject_cast<QLabel*>(ui->verticalLayout_2->itemAt(i)->widget())) {
                label->setStyleSheet("");
            }
        }
    }

    // Show a message box if no match is found

    if (!matchFound && !searchTerm.isEmpty()) {
        QMessageBox::information(this, "No Match Found", "No match found for the entered search term.");
    }
}

void stock_shahzaib::on_buttonAddNewItem_clicked()
{
    bool ok;
    QString newItemName = QInputDialog::getText(this, "Add New Item", "Enter the name for the new item:", QLineEdit::Normal, "", &ok);

    if (ok && !newItemName.isEmpty()) {
        int newQuantity = QInputDialog::getInt(this, "Add New Item", QString("Enter quantity for %1:").arg(newItemName),
                                               0, 0, 1000, 1, &ok);

        if (ok) {

            // Display the new item

            displayStockItem(newItemName, newQuantity);

            // Save the new item to file

            on_buttonSave_clicked();
        }
    }
}

void stock_shahzaib::on_buttonSave_clicked()
{
    QString fileName = "D:/OL LAPTOP/PROJECT/with files (sorry dawwg)/Stock_files/stock.txt";
    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug() << "file not open to write";
        return;
    }

    QTextStream out(&file);

    // Go through labels and save them to the file

    for (int i = 0; i < ui->verticalLayout_2->count(); ++i) {
        if (QLabel *label = qobject_cast<QLabel*>(ui->verticalLayout_2->itemAt(i)->widget())) {
            QString labelText = label->text();
            out << labelText.split(':').join(":").trimmed() << "\n";
        }
    }

    file.close();
    qDebug() << "File saved successfully.";
}

void stock_shahzaib::on_buttonSearch_clicked()
{
    // Get the search term from the search bar

    QString searchTerm = ui->lineEditSearch->text().trimmed();

    // Check if the search term is empty

    if (searchTerm.isEmpty()) {
        QMessageBox::information(this, "No Value Entered", "Please enter a value in the search bar.");
        return;
    }

    // Trigger the search when the search button is clicked

    onSearchTextChanged();
}

