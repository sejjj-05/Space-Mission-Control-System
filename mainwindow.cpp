#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "planetinfowindow.h"
#include <QGraphicsDropShadowEffect>
#include "spacewidget.h"
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->chatBox->hide();

    qApp->setStyleSheet(
        "QMainWindow { background-color: #0d1117; color: white; }"
        "QLabel { color: white; }"
        "QPushButton { background-color: #1f6feb; color: white; border-radius: 8px; padding: 6px; }"
        "QPushButton:hover { background-color: #388bfd; }"
        "QLineEdit { background-color: #161b22; color: white; border-radius: 6px; padding: 5px; }"
        "QListWidget { background: transparent; color: white; }"
        );

    QGraphicsDropShadowEffect *glow = new QGraphicsDropShadowEffect(this);
    glow->setBlurRadius(20);
    glow->setColor(QColor(31, 111, 235));
    glow->setOffset(0);

    ui->robotBtn->setGraphicsEffect(glow);
    addMessage("Hello Commander 🚀\nI am your Space Assistant.\nHow can I help you?\nYou can say hello or ask any of these - \nmission, create, info or status! \nSuggestion - Please dont use CAPS!😉", false);

    ui->chatDisplay->setStyleSheet(
        "background-color: #0d1117; color: white; padding: 10px;"
        );

    connect(ui->chatInput, &QLineEdit::returnPressed,
            this, &MainWindow::on_sendBtn_clicked);

    ui->chatBox->setStyleSheet(
        "QFrame { background:#1e1e2f; border-radius:15px; }"
        "QListWidget { background:transparent; border:none; }"
        "QLineEdit { background:#2d2d44; color:white; border-radius:8px; padding:5px; }"
        );

    this->setStyleSheet(
        "QMainWindow { background: transparent; }"

        "QPushButton {"
        " background-color: rgba(31, 111, 235, 180);"
        " color: white;"
        " border-radius: 10px;"
        " padding: 8px;"
        "}"

        "QLineEdit {"
        " background-color: rgba(30, 30, 47, 180);"
        " color: white;"
        " border-radius: 8px;"
        "}"

        "QListWidget {"
        " background-color: rgba(22, 27, 34, 180);"
        " color: white;"
        "}"

        "QLabel { color: white; }"
        );

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 0);
    shadow->setColor(Qt::black);

    ui->missionList->setGraphicsEffect(shadow);

    // Create background widget INSIDE centralwidget
    SpaceWidget *space = new SpaceWidget(ui->centralwidget);

    // Make it full size
    space->setGeometry(ui->centralwidget->rect());

    // Send it to back
    space->lower();

    // Make sure it doesn't block clicks
    space->setAttribute(Qt::WA_TransparentForMouseEvents);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::addMessage(QString msg, bool isUser)
{
    QListWidgetItem *item = new QListWidgetItem();

    QWidget *widget = new QWidget();
    QLabel *label = new QLabel(msg);

    label->setWordWrap(true);

    if(isUser)
        label->setStyleSheet("background:#1f6feb; color:white; padding:8px; border-radius:10px;");
    else
        label->setStyleSheet("background:#2d2d44; color:white; padding:8px; border-radius:10px;");

    QHBoxLayout *layout = new QHBoxLayout(widget);

    if(isUser) {
        layout->addStretch();
        layout->addWidget(label);
    } else {
        layout->addWidget(label);
        layout->addStretch();
    }

    widget->setLayout(layout);

    item->setSizeHint(widget->sizeHint());

    ui->chatDisplay->addItem(item);
    ui->chatDisplay->setItemWidget(item, widget);

    ui->chatDisplay->scrollToBottom();
}

void MainWindow::on_createBtn_clicked()
{
    QString name = ui->missionInput->text();
    QString astronaut = ui->astronautInput->text();

    if(name.isEmpty() || astronaut.isEmpty()) {
        ui->statusLabel->setText("Enter all details!");
        return;
    }

    Mission m;
    m.name = name;
    m.astronaut = astronaut;
    m.status = "Pending 🚀";

    missions.push_back(m);

    ui->statusLabel->setText("Mission Created!");

    // Clear inputs
    ui->missionInput->clear();
    ui->astronautInput->clear();
}


void MainWindow::on_viewBtn_clicked()
{
    ui->missionList->clear();

    for(const auto &m : missions) {
        QString item = "Mission: " + m.name +
                       " | Astronaut: " + m.astronaut +
                       " | Status: " + m.status;

        ui->missionList->addItem(item);
    }

    ui->statusLabel->setText("Missions Displayed!");
}


void MainWindow::on_updateBtn_clicked()
{
    int index = ui->missionList->currentRow();

    if(index < 0) {
        ui->statusLabel->setText("Select a mission!");
        return;
    }

    missions[index].status = "Completed 🎉";

    ui->statusLabel->setText("🚀 Mission Completed!");
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    SpaceWidget *space = findChild<SpaceWidget *>();
    if(space)
        space->setGeometry(ui->centralwidget->rect());
}


void MainWindow::on_robotBtn_clicked()
{
    if(ui->chatBox->isVisible()) {
        QPropertyAnimation *anim = new QPropertyAnimation(ui->chatBox, "geometry");
        anim->setDuration(300);
        anim->setStartValue(ui->chatBox->geometry());
        anim->setEndValue(QRect(width(), ui->chatBox->y(), ui->chatBox->width(), ui->chatBox->height()));
        anim->start();

        connect(anim, &QPropertyAnimation::finished, [=]() {
            ui->chatBox->hide();
        });
    } else {
        ui->chatBox->show();

        QPropertyAnimation *anim = new QPropertyAnimation(ui->chatBox, "geometry");
        anim->setDuration(300);
        anim->setStartValue(QRect(width(), ui->chatBox->y(), ui->chatBox->width(), ui->chatBox->height()));
        anim->setEndValue(QRect(width()-ui->chatBox->width(), ui->chatBox->y(),
                                ui->chatBox->width(), ui->chatBox->height()));
        anim->start();
    }
}


void MainWindow::on_sendBtn_clicked()
{
    QString userMsg = ui->chatInput->text();
    if(userMsg.isEmpty()) return;

    addMessage(userMsg, true);
    ui->chatInput->clear();

    // Create typing message
    typingItem = new QListWidgetItem("Bot is typing");
    ui->chatDisplay->addItem(typingItem);

    dotCount = 0;

    typingTimer = new QTimer(this);

    connect(typingTimer, &QTimer::timeout, this, [=]() {
        QString dots = "";
        for(int i = 0; i < dotCount; i++)
            dots += ".";

        typingItem->setText("🤖 typing" + dots);

        dotCount = (dotCount + 1) % 4;
    });

    typingTimer->start(300);

    // After delay, show real reply
    QTimer::singleShot(1500, this, [=]() {

        typingTimer->stop();
        delete typingTimer;

        delete ui->chatDisplay->takeItem(ui->chatDisplay->row(typingItem));

        QString reply;

        if(userMsg.contains("hello", Qt::CaseInsensitive))
            reply = "Hello Commander 🚀 How can I assist you?";
        else if(userMsg.contains("mission", Qt::CaseInsensitive))
            reply = "You can create and manage missions easily.😊";
        else if(userMsg.contains("create", Qt::CaseInsensitive))
            reply = "Fill details and click Create Mission.😊";
        else if(userMsg.contains("status", Qt::CaseInsensitive))
            reply = "All systems operational ✅";
        else if(userMsg.contains("info", Qt::CaseInsensitive))
            reply = "Fill the details of the mission and astronaut and click Get Planet Info.😊";
        else if(userMsg.contains("bye", Qt::CaseInsensitive))
            reply = "Bye Commander 🚀 See you next time!";
        else
            reply = "Hmm... I’m still learning 🤖";

        addMessage(reply, false);
    });
}
void MainWindow::on_infoBtn_clicked()
{
    QString planet = ui->missionInput->text();

    PlanetInfoWindow *infoWin = new PlanetInfoWindow();
    infoWin->setPlanetInfo(planet);
    infoWin->show();
}

