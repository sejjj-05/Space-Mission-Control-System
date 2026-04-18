#ifndef PLANETINFOWINDOW_H
#define PLANETINFOWINDOW_H

#include <QWidget>

namespace Ui {
class PlanetInfoWindow;
}

class PlanetInfoWindow : public QWidget
{
    Q_OBJECT

public:
    explicit PlanetInfoWindow(QWidget *parent = nullptr);
    ~PlanetInfoWindow();
    void setPlanetInfo(QString name);

private slots:
    void on_backBtn_clicked();

private:
    Ui::PlanetInfoWindow *ui;
};

#endif // PLANETINFOWINDOW_H
