#include "planetinfowindow.h"
#include "ui_planetinfowindow.h"
#include <QPixmap>

PlanetInfoWindow::PlanetInfoWindow(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::PlanetInfoWindow)
{
    ui->setupUi(this);
}

PlanetInfoWindow::~PlanetInfoWindow()
{
    delete ui;
}

void PlanetInfoWindow::setPlanetInfo(QString name)
{
    QString info;
    QPixmap img;

    name = name.toLower();

    if(name.contains("mars")) {
        info = "The 4th planet from the Sun. Known as the Red Planet due to iron oxide on its surface.";
        img.load(":/images/images/mars.jpg");
    }
    else if(name.contains("mercury")) {
        info = "Closest planet to the Sun and has extreme temperature changes.";
        img.load(":/images/images/mercury.jpg");
    }
    else if(name.contains("venus")) {
        info = "Hottest planet due to its thick carbon dioxide atmosphere.";
        img.load(":/images/images/venus.jpg");
    }
    else if(name.contains("earth")) {
        info = "The only known planet that supports life.";
        img.load(":/images/images/earth.jpg");
    }
    else if(name.contains("jupiter")) {
        info = "The largest planet with a giant storm called the Great Red Spot.";
        img.load(":/images/images/jupiter.jpg");
    }
    else if(name.contains("saturn")) {
        info = "Famous for its beautiful ring system made of ice and rock.";
        img.load(":/images/images/saturn.jpg");
    }
    else if(name.contains("uranus")) {
        info = "Rotates on its side, making it unique among planets.";
        img.load(":/images/images/uranus.jpg");
    }
    else if(name.contains("neptune")) {
        info = "Known for its strong winds and deep blue color.";
        img.load(":/images/images/neptune.jpg");
    }
    else if(name.contains("moon")) {
        info = "Earth’s only natural satellite, responsible for tides and visible phases.";
        img.load(":/images/images/moon.jpg");
    }
    else if(name.contains("sun")) {
        info = "The star at the center of our solar system that provides light and energy.";
        img.load(":/images/images/sun.jpg");
    }
    else {
        info = "No data available.";
    }

    ui->infoText->setText(info);
    ui->imageLabel->setPixmap(img.scaled(450,450, Qt::KeepAspectRatio));
    ui->imageLabel->setAlignment(Qt::AlignCenter);
}

void PlanetInfoWindow::on_backBtn_clicked()
{
    this->close();
}

