#ifndef SPACEWIDGET_H
#define SPACEWIDGET_H

#include <QWidget>
#include <QTimer>
#include <vector>
#include <QPixmap>
#include <QPainter>
#include <QColor>
#include <Qt>

struct Star {
    int x, y, speed;
};

struct ShootingStar {
    float x, y;
    float vx, vy;
    int length;
};

class SpaceWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SpaceWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event);

private:
    QTimer timer;
    std::vector<Star> stars;
    int rocketX;
    int rocketY;
    QPixmap rocketImg;
    std::vector<ShootingStar> shootingStars;
};

#endif