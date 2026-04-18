#include "spacewidget.h"
#include <QPainter>
#include <cstdlib>

SpaceWidget::SpaceWidget(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setFocusPolicy(Qt::NoFocus);

    rocketImg.load(":/rocket.png");
    rocketX = 0;
    rocketY = 1;

    // Create stars
    for(int i = 0; i < 550; i++) {
        stars.push_back({rand() % 800, rand() % 400, rand() % 3 + 1});
    }

    connect(&timer, &QTimer::timeout, this, [=]() {

        // Move stars
        for(auto &s : stars) {
            s.y += s.speed;
            if(s.y > height()) s.y = 0;
        }

        // Move rocket
        rocketX += 3;     // move right
        rocketY -= 3;     // move up

        // Reset when out of screen
        if(rocketX > width() || rocketY < 0) {
            rocketX = 0;
            rocketY = height();   // restart from bottom
        }

        update(); // redraw
    });

    timer.start(30); // animation speed

    // ⭐ initialize shooting stars
    for(int i = 0; i < 5; i++) {
        ShootingStar s;
        s.x = - (rand() % 800);   // different starting delay
        s.y = rand() % height();

        s.vx = 4 + rand()%3;   // speed X
        s.vy = 4 + rand()%3;   // speed Y

        s.length = 30 + rand()%20;

        shootingStars.push_back(s);

        s.vx = 3 + rand()%3;
        s.vy = 3 + rand()%3;
    }
}

void SpaceWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    // Background
    QLinearGradient gradient(0, 0, 0, height());

    // 🌌 Galaxy colors (top → bottom)
    gradient.setColorAt(0.0, QColor(10, 10, 30));     // dark blue
    gradient.setColorAt(0.5, QColor(40, 0, 60));      // purple
    gradient.setColorAt(1.0, QColor(0, 0, 0));        // black

    painter.fillRect(rect(), gradient);

    QRadialGradient glow(width()/2, height()/3, 300);

    glow.setColorAt(0.0, QColor(100, 0, 150, 80));  // soft purple glow
    glow.setColorAt(1.0, QColor(0, 0, 0, 0));

    painter.setBrush(glow);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(width()/2 - 300, height()/3 - 300, 600, 600);

    // Draw stars
    painter.setPen(QColor(255, 255, 255, rand() % 255));
    for(auto &s : stars) {
        painter.drawPoint(s.x, s.y);
    }

    // Draw rocket
    painter.drawPixmap(rocketX, rocketY, 60, 60, rocketImg);

    painter.setBrush(QColor(255, 0, 0, 180));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(rocketX-5, rocketY+20, 10, 15);

    // 🌠 shooting stars
    painter.setRenderHint(QPainter::Antialiasing);

    for(auto &s : shootingStars)
    {
        // 🔄 Move
        s.x += s.vx;
        s.y += s.vy;

        // 🌟 Draw glowing head
        painter.setBrush(QColor(255,255,255));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QPointF(s.x, s.y), 3, 3);

        // ✨ Draw fading trail
        for(int i = 0; i < s.length; i++)
        {
            float alpha = 255.0 * (1.0 - (float)i / s.length);

            painter.setPen(QPen(QColor(255,255,255, alpha), 2));

            float tx = s.x - i * s.vx * 0.5;
            float ty = s.y - i * s.vy * 0.5;

            painter.drawPoint(QPointF(tx, ty));
        }

        // 🔁 Reset when out of screen
        if(s.x > width() || s.y > height())
        {
            if(rand() % 2 == 0) {
                // enter from left
                s.x = - (rand() % 200);
                s.y = rand() % height();
            } else {
                // enter from top
                s.x = rand() % width();
                s.y = - (rand() % 200);
            }
        }
    }
}