#include "cook_timer.h"
#include "ui_cook_timer.h"
#include <QTimer>
#include <QLCDNumber>

cook_timer::cook_timer(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::cook_timer)
{
    ui->setupUi(this);
}

cook_timer::~cook_timer()
{
    delete ui;
}
//function to get the cooktime and process it to be used
int getcooktime(const QString& timetocook)
{
    //timetocook = "20 min";
    qDebug() << "Time to cook in the getcooktime function: " << timetocook; // Check the extracted value second time
    int hours = 0;
    int minutes = 0;
    int finalsec = 0;  //to store the final calculted time in seconds

    QStringList sections = timetocook.split(" "); //.split is a builtin function to seperate buch of data like "1 hr" to ("1", "hr")

    qDebug() << "Split Sections:" << sections; // Print sections
    qDebug() << "Sections size:" << sections.size(); // Check sections size

    for (int i = 0; i < sections.size(); ++i)
    {
        if (sections[i] == "hr" || sections[i] == "hrs" || sections[i] == "hour" || sections[i] == "hours")
        {
           bool ok;
           hours = sections[i - 1].toInt(&ok);

           qDebug() << "Hr:" << hours; //CHECK
        }
        if (sections[i] == "min" || sections[i] == "mins" || sections[i] == "minute" || sections[i] == "minutes")
        {
            bool ok;
            minutes = sections[i - 1].toInt(&ok);

            qDebug() << "Min:" << minutes; //CHECK
        }
    }
    minutes = minutes + (hours * 60);
    finalsec = minutes * 60;

    qDebug() << "Hours:" << hours << "Minutes:" << minutes << "FinalSec:" << finalsec; // to check if its working

    return finalsec;
}


// Function to start the timer
//void cook_timer::startCookTimer(const QString& timetocook)
void cook_timer::startCookTimer(const QString& timetocook, const QString& name_timer)
{
    QDialog* cookTimerDialog = new QDialog(parentWidget()); //changedtomakebothresponsive
    //Ui::cook_timer ui;
    //ui.setupUi(cookTimerDialog);

    Ui::cook_timer* ui = new Ui::cook_timer;
    ui->setupUi(cookTimerDialog);

    QLCDNumber* lcdTimer = cookTimerDialog->findChild<QLCDNumber*>("lcdTimer");

    int totalSeconds = getcooktime(timetocook); // Total time in seconds (adjust as needed)
    qDebug() << "Total seconds for the timer:" << totalSeconds; //to check if the correct value is read in the totalsecs

    //ui-> Recipe_name->setText(recipename_timer); //displaying recipe
    qDebug() << "name_timer in function start cook time:" << name_timer;
    ui-> timer_name->setText(name_timer); //displaying recipe

    //change: QTimer *timer = new QTimer();
    //QTimer *timer = new QTimer(cookTimerDialog); //changedtomakebothresponsive //changed further to correct resume pause buttons
    timer = new QTimer(cookTimerDialog); //since QTimer *timer declaed as memebers in cook_timer.h
     QObject::connect(timer, &QTimer::timeout, [=]() mutable {
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;
        lcdTimer->display(QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0')));
        totalSeconds--;

        if (totalSeconds < 0)
        {
            timer->stop(); // Stop the timer when it reaches zero
            // Optionally perform other actions upon timer completion
        }
    });

   // timer->start(1000); // Update display every 1 second (1000ms)

    QPushButton* pauseButton = cookTimerDialog->findChild<QPushButton*>("pauseButton");
    QPushButton* resumeButton = cookTimerDialog->findChild<QPushButton*>("resumeButton");

    // Connect the Pause and Resume buttons to the corresponding slots
    QObject::connect(pauseButton, &QPushButton::clicked, this, &cook_timer::pauseTimer);
    QObject::connect(resumeButton, &QPushButton::clicked, this, &cook_timer::resumeTimer);

    timer->start(1000); // Update display every 1 second (1000ms)

    cookTimerDialog->setAttribute(Qt::WA_DeleteOnClose); //changedto make boothresponsive
    cookTimerDialog->show(); // Show the dialog
}

void cook_timer::pauseTimer() {
    if (timer && timer->isActive()) {
        timer->stop();
    }
}

void cook_timer::resumeTimer() {
    if (timer && !timer->isActive()) {
        timer->start();
    }
}
