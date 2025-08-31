#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class TimersTableModel;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    TimersTableModel *timerTableModel() const;

public slots:
    void add();
    void remove();

private:
    Ui::MainWindow *ui;
    void _connectSlots();
};
#endif // MAINWINDOW_H
