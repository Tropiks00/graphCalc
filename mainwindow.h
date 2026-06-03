#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "QPushButton"
#include "QLineEdit"
#include "QLabel"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    QPushButton* buttonBuild;
    QLineEdit* func;
    QLabel* funcLabel;

    QLineEdit* domainMin;
    QLineEdit* domainMax;
    QLabel* dminLabel;
    QLabel* dmaxLabel;

    QLineEdit* rangeMin;
    QLineEdit* rangeMax;
    QLabel* eminLabel;
    QLabel* emaxLabel;

    bool calculate(QString Qfs, double &res);

private:
    Ui::MainWindow *ui;

public slots:

private slots:
    void buildGraph();
};

#endif // MAINWINDOW_H
