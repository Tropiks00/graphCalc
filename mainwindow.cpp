#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QPushButton"
#include "QPixmap"
#include "math.h"
#include "QPainter"
#include "QPen"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    resize(800, 600);
    buttonBuild = new QPushButton(this);
    buttonBuild->setGeometry(width() - 110, 10, 100, 30);
    connect(buttonBuild, SIGNAL(clicked()), this, SLOT(buildGraph()));
    func = new QLineEdit(this);
    func->setGeometry(50, 10, width() - 170, 30);
    funcLabel = new QLabel(this);
    funcLabel->setText("f(x)");
    funcLabel->setStyleSheet("font-size: 14pt");
    funcLabel->setGeometry(10, 10, 40, 30);

    dminLabel = new QLabel(this);
    dminLabel->setGeometry(width() - 110, 50, 100, 30);
    dminLabel->setText("D(x), min");
    dminLabel->setStyleSheet("font-size: 14pt");
    domainMin = new QLineEdit(this);
    domainMin->setGeometry(width() - 110, 90, 100, 30);

    dmaxLabel = new QLabel(this);
    dmaxLabel->setGeometry(width() - 110, 130, 100, 30);
    dmaxLabel->setText("D(x), max");
    dmaxLabel->setStyleSheet("font-size: 14pt");
    domainMax = new QLineEdit(this);
    domainMax->setGeometry(width() - 110, 170, 100, 30);

    eminLabel = new QLabel(this);
    eminLabel->setGeometry(width() - 110, 210, 100, 30);
    eminLabel->setText("E(x), min");
    eminLabel->setStyleSheet("font-size: 14pt");
    rangeMin = new QLineEdit(this);
    rangeMin->setGeometry(width() - 110, 250, 100, 30);

    emaxLabel = new QLabel(this);
    emaxLabel->setGeometry(width() - 110, 290, 100, 30);
    emaxLabel->setText("E(x), max");
    emaxLabel->setStyleSheet("font-size: 14pt");
    rangeMax = new QLineEdit(this);
    rangeMax->setGeometry(width() - 110, 330, 100, 30);

    buildGraph();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::buildGraph(){
    QPixmap pm(width() - 130, height() - 60);
    pm.fill(QColor(246, 244, 241));
    ui->label->setGeometry(10, 50, pm.width(), pm.height());
    const double pi = acos(-1);
    double xmin = domainMin->text() == "" ? -10 : domainMin->text().toDouble();
    double xmax = domainMax->text() == "" ? 10 : domainMax->text().toDouble();

    if(-xmin == xmax || -xmin + xmax == 10 || -xmin + xmax == 5 || -xmin + xmax == 2.5 || -xmin + xmax == 1.125){
        xmin += 0.001;
    }

    double ymin, ymax;
    double yTempMin = 0, yTempMax = 0;
    double x = 0, y = 0;
    int xgmin = 0;
    int xgmax = ui->label->width();
    int ygmin = 0;
    int ygmax = ui->label->height();
    double kx = (xgmax - xgmin) / (xmax - xmin);
    double x_0 = xgmin - kx * xmin;

    x = xmin;
    while(x < xmax){
        if(!calculate(func->text().replace(QRegularExpression("x"), "(" + QString::number(x) + ")"), y)){
            if(y < yTempMin)
                yTempMin = y;
            if(y > yTempMax)
                yTempMax = y;
        }
        x += 0.1 / kx;
    }
    //dminLabel->setText(QString::number(yTempMin));
    //dmaxLabel->setText(QString::number(yTempMax));
    if(abs(yTempMin) > 5 * abs(xmin))
        yTempMin = 5 * xmin;
    if(abs(yTempMax) > 5 * abs(xmax))
        yTempMax = 5 * xmax;
    //eminLabel->setText(QString::number(yTempMin));
    //emaxLabel->setText(QString::number(yTempMax));

    if(rangeMin->text() == "" && func->text() == "")
        ymin = -1;
    else if(rangeMin->text() == "")
        ymin = yTempMin;
    else
        ymin = rangeMin->text().toDouble();
    if(rangeMax->text() == "" && func->text() == "")
        ymax = 1;
    else if(rangeMax->text() == "")
        ymax = yTempMax;
    else
        ymax = rangeMax->text().toDouble();

    double ky = (ygmin - ygmax) / (ymax - ymin);
    double y_0 = ygmin - ky * ymax;
    QPainter painter;
    painter.begin(&pm);
    painter.drawLine(xgmin, y_0, xgmax, y_0);
    painter.drawLine(x_0, ygmin, x_0, ygmax);
    QPainterPath path;
    x = xmin;
    while(calculate(func->text().replace(QRegularExpression("x"), "(" + QString::number(x) + ")"), y) && x < xmax){
        path.moveTo(int(xgmin + kx * (x - xmin)), int(ygmin + ky * (y - ymax)));
        x += 0.1 / kx;
    }
    if(!calculate(func->text().replace(QRegularExpression("x"), "(" + QString::number(x) + ")"), y)){
        path.moveTo(int(xgmin + kx * (x - xmin)), int(ygmin + ky * (y - ymax)));
    }
    x = xmin;
    bool outOfBounds = false;
    while(x < xmax){
        int xg, yg;
        if(!calculate(func->text().replace(QRegularExpression("x"), "(" + QString::number(x) + ")"), y)){
            xg = int(xgmin + kx * (x - xmin));
            yg = int(ygmin + ky * (y - ymax));
            if(outOfBounds)
                path.moveTo(xg, yg);
            else
                path.lineTo(xg, yg);
            if(yg > ygmax || yg < ygmin)
                outOfBounds = true;
            else
                outOfBounds = false;
        }
        else{
            xg = int(xgmin + kx * (x - xmin));
            yg = int(ygmin + ky * (y - ymax));
            path.moveTo(xg,yg);
        }
            x += 0.1 / kx;
    }
    QPen pen;
    pen.setColor(QColor(255, 0, 0));
    painter.setPen(pen);
    painter.drawPath(path);
    ui->label->setPixmap(pm);
    painter.end();
}
