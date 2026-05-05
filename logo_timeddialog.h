#ifndef LOGO_TIMEDDIALOG_H
#define LOGO_TIMEDDIALOG_H

#include <QDialog>
#include <QTimer>
#include "dialog.h"

namespace Ui {
class logo_timedDialog;
}

class logo_timedDialog : public QDialog
{
    Q_OBJECT

public:
    explicit logo_timedDialog(QWidget *parent = nullptr);
    ~logo_timedDialog();

public slots:
    void openMainDialog();

private:
    Ui::logo_timedDialog *ui;
    QTimer* timer; //to manage the delay
};

#endif // LOGO_TIMEDDIALOG_H
