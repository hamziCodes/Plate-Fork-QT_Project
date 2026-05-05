#include "logo_timeddialog.h"
#include "ui_logo_timeddialog.h"
#include "dialog.h"

logo_timedDialog::logo_timedDialog(QWidget *parent) :QDialog(parent), ui(new Ui::logo_timedDialog)
{
    ui -> setupUi(this);
    timer=(new QTimer(this));
    connect(timer, &QTimer::timeout, this, &logo_timedDialog::openMainDialog);
    timer->start(3000); // Start the timer to trigger after 3 seconds
}

void logo_timedDialog::openMainDialog() {
    Dialog secondDialog;
    secondDialog.exec(); // Open the second dialog
    close(); // Close the first dialog
}

// Destructor definition to clean up allocated resources
logo_timedDialog::~logo_timedDialog() {
    delete timer; // Delete the timer object if it was created with new
}
