#include <QInputDialog>

#include "TimersTableModel.h"

#include "MainWindow.h"
#include "./ui_MainWindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableView->setModel(
                new TimersTableModel{QString{}, ui->tableView});
    _connectSlots();
}

MainWindow::~MainWindow()
{
    delete ui;
}

TimersTableModel *MainWindow::timerTableModel() const
{
    return static_cast<TimersTableModel *>(
                ui->tableView->model());
}

void MainWindow::add()
{
    const auto &text = QInputDialog::getText(
                this,
                "Text",
                "Enter the text");
    if (!text.isEmpty())
    {
        timerTableModel()->add(
                    text,
                    QTime{0, 0, 10});
    }
}

void MainWindow::remove()
{
    const auto &selIndexes = ui->tableView->selectionModel()->selectedIndexes();
    if (selIndexes.size() > 0)
    {
        timerTableModel()->remove(selIndexes.first());
    }
}

void MainWindow::_connectSlots()
{
    connect(ui->buttonAdd,
            &QPushButton::clicked,
            this,
            &MainWindow::add);
    connect(ui->buttonRemove,
            &QPushButton::clicked,
            this,
            &MainWindow::remove);
}

