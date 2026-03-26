#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDoubleValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->inputLength->setValidator(new QDoubleValidator(this));
    ui->inputMass->setValidator(new QDoubleValidator(this));
    ui->inputTemp->setValidator(new QDoubleValidator(this));

    connect(ui->convertLength, &QPushButton::clicked, this, &MainWindow::convertLength);
    connect(ui->convertMass, &QPushButton::clicked, this, &MainWindow::convertMass);
    connect(ui->convertTemp, &QPushButton::clicked, this, &MainWindow::convertTemp);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::convertLength()
{
    bool ok;
    double value = ui->inputLength->text().toDouble(&ok);
    if (!ok) {
        ui->outputLength->clear();
        return;
    }

    QString fromUnit = ui->unitFromLength->currentText();
    QString toUnit = ui->unitToLength->currentText();

    double meters = 0.0;
    if (fromUnit == "meters (m)") meters = value;
    else if (fromUnit == "kilometers (km)") meters = value * 1000.0;
    else if (fromUnit == "miles (mi)") meters = value * 1609.344;
    else if (fromUnit == "feet (ft)") meters = value * 0.3048;
    else if (fromUnit == "inches (in)") meters = value * 0.0254;

    double result = 0.0;
    if (toUnit == "meters (m)") result = meters;
    else if (toUnit == "kilometers (km)") result = meters / 1000.0;
    else if (toUnit == "miles (mi)") result = meters / 1609.344;
    else if (toUnit == "feet (ft)") result = meters / 0.3048;
    else if (toUnit == "inches (in)") result = meters / 0.0254;

    ui->outputLength->setText(QString::number(result));
}

void MainWindow::convertMass()
{
    bool ok;
    double value = ui->inputMass->text().toDouble(&ok);
    if (!ok) {
        ui->outputMass->clear();
        return;
    }

    QString fromUnit = ui->unitFromMass->currentText();
    QString toUnit = ui->unitToMass->currentText();

    double kg = 0.0;
    if (fromUnit == "kilograms (kg)") kg = value;
    else if (fromUnit == "pounds (lb)") kg = value * 0.45359237;
    else if (fromUnit == "ounces (oz)") kg = value * 0.028349523125;

    double result = 0.0;
    if (toUnit == "kilograms (kg)") result = kg;
    else if (toUnit == "pounds (lb)") result = kg / 0.45359237;
    else if (toUnit == "ounces (oz)") result = kg / 0.028349523125;

    ui->outputMass->setText(QString::number(result));
}

void MainWindow::convertTemp()
{
    bool ok;
    double value = ui->inputTemp->text().toDouble(&ok);
    if (!ok) {
        ui->outputTemp->clear();
        return;
    }

    QString fromUnit = ui->unitFromTemp->currentText();
    QString toUnit = ui->unitToTemp->currentText();

    double celsius = 0.0;
    if (fromUnit == "Celsius (°C)") celsius = value;
    else if (fromUnit == "Fahrenheit (°F)") celsius = (value - 32.0) * 5.0 / 9.0;
    else if (fromUnit == "Kelvin (K)") celsius = value - 273.15;

    double result = 0.0;
    if (toUnit == "Celsius (°C)") result = celsius;
    else if (toUnit == "Fahrenheit (°F)") result = celsius * 9.0 / 5.0 + 32.0;
    else if (toUnit == "Kelvin (K)") result = celsius + 273.15;

    ui->outputTemp->setText(QString::number(result));
}
