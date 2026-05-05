#ifndef COOK_TIMER_H
#define COOK_TIMER_H

#include <QDialog>
#include "ui_cook_timer.h"

namespace Ui {
class cook_timer;
}

class cook_timer : public QDialog
{
    Q_OBJECT

public:
    explicit cook_timer(QWidget *parent = nullptr);
    ~cook_timer();

    //void startCookTimer(const QString& timetocook);
    void startCookTimer(const QString& timetocook, const QString& name_timer);
private slots:
    void pauseTimer();
    void resumeTimer();

private:
    Ui::cook_timer *ui;
    QTimer *timer;
    //QLabel *Recipe_name;

};

#endif // COOK_TIMER_H
