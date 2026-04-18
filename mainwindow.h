#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include <QTimer>
#include <QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct Mission {
    QString name;
    QString astronaut;
    QString status;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void resizeEvent(QResizeEvent *event);

private slots:
    void on_createBtn_clicked();

    void on_viewBtn_clicked();

    void on_updateBtn_clicked();

    void on_sendBtn_clicked();

    void on_robotBtn_clicked();

    void on_infoBtn_clicked();

private:
    Ui::MainWindow *ui;
    std::vector<Mission> missions;
    void addMessage(QString msg, bool isUser);

    QTimer *typingTimer;
    int dotCount = 0;
    QListWidgetItem *typingItem;
};
#endif // MAINWINDOW_H
