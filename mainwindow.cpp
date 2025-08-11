#include "mainwindow.h"
#include <QGridLayout>
#include <QIcon>
#include <QDebug>
#include <QGroupBox>
#include <cmath>
#include <QTimer>
#include <QComboBox>
#include <QLabel>
#include <QFormLayout>

// Conversion factors
const double KM_TO_MILE = 0.621371;
const double M_TO_FT = 3.28084;
const double CM_TO_INCH = 0.393701;
const double LITER_TO_GALLON = 0.264172;
const double CUBICM_TO_CUBICFT = 35.3147;
const double KG_TO_LB = 2.20462;
const double GRAM_TO_OZ = 0.035274;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), result(0), waitingForOperand(true), hasDecimal(false)
{
    setWindowTitle("Super Calculator");
    resize(400, 600);
    setMinimumSize(350, 500);

    setupUI();
    setupDrawer();
    setupCalculator();
    setupUnitConversions();
    setupConnections();
    setupStyles();
}

void MainWindow::setupUI() {
    centralWidget = new QWidget(this);
    mainLayout = new QHBoxLayout(centralWidget);
    contentLayout = new QVBoxLayout(); // Initialize contentLayout here

    // Set the central widget
    setCentralWidget(centralWidget);
}

void MainWindow::setupDrawer() {
    drawer = new QWidget(this);
    drawerLayout = new QVBoxLayout(drawer);
    drawer->setFixedWidth(0); // Initially collapsed

    menuButton = new QPushButton("☰", this);
    menuButton->setFixedSize(40, 40);
    menuButton->setStyleSheet("font-size: 20px;");

    unitList = new QListWidget(this);
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/basic.svg"), "Basic Calculator"));
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/scientific.svg"), "Scientific Calculator")); // Placeholder for future
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/lenght.svg"), "Length Conversion"));
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/volume.svg"), "Volume Conversion"));
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/currency.svg"), "Currency Conversion"));
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/temperature.svg"), "Temperature Conversion"));
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/weight.svg"), "Weight Conversion"));
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/area.svg"), "Area Conversion")); // New
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/data.svg"), "Data Conversion")); // New
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/speed.svg"), "Speed Conversion")); // New
    unitList->addItem(new QListWidgetItem(QIcon(":/images/icons/time.svg"), "Time Conversion")); // New

    drawerLayout->addWidget(unitList);

    // Add drawer to the main layout
    mainLayout->addWidget(drawer);
    mainLayout->addLayout(contentLayout); // Add contentLayout to mainLayout
}


void MainWindow::setupCalculator() {
    QWidget *calculatorPage = new QWidget(this);
    QVBoxLayout *calculatorLayout = new QVBoxLayout(calculatorPage);

    display = new QLineEdit("0", this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setFixedHeight(70);
    display->setStyleSheet("font-size: 30px; padding: 10px; border: 1px solid #ccc; border-radius: 8px; background-color: #f0f0f0;");
    calculatorLayout->addWidget(display);

    QGridLayout *buttonsLayout = new QGridLayout();

    // Calculator buttons
    QStringList buttonTexts = {
        "C", "±", "%", "/",
        "7", "8", "9", "*",
        "4", "5", "6", "-",
        "1", "2", "3", "+",
        "0", ".", "←", "="
    };

    int row = 0, col = 0;
    for (const QString &text : buttonTexts) {
        QPushButton *button = new QPushButton(text, this);
        button->setFixedSize(70, 70);
        button->setStyleSheet("font-size: 22px;");
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        if (text.at(0).isDigit() || text == ".") {
            digitButtons.append(button);
            connect(button, &QPushButton::clicked, this, &MainWindow::handleDigit);
        } else {
            opButtons[text] = button;
            if (text == "C") {
                connect(button, &QPushButton::clicked, this, &MainWindow::handleClear);
            } else if (text == "←") {
                connect(button, &QPushButton::clicked, this, &MainWindow::handleBackspace);
            } else if (text == "=") {
                connect(button, &QPushButton::clicked, this, &MainWindow::handleEquals);
            } else if (text == "±") {
                connect(button, &QPushButton::clicked, this, &MainWindow::handleSign);
            } else if (text == ".") {
                connect(button, &QPushButton::clicked, this, &MainWindow::handleDot);
            }
            else {
                connect(button, &QPushButton::clicked, this, &MainWindow::handleOperation);
            }
        }
        buttonsLayout->addWidget(button, row, col);
        col++;
        if (col == 4) {
            col = 0;
            row++;
        }
    }
    calculatorLayout->addLayout(buttonsLayout);

    stack = new QStackedWidget(this); // Initialize stack here
    stack->addWidget(calculatorPage); // Add calculator page as the first page
    contentLayout->addWidget(menuButton);
    contentLayout->addWidget(stack); // Add stack to contentLayout
}


void MainWindow::setupConnections() {
    connect(menuButton, &QPushButton::clicked, this, &MainWindow::toggleDrawer);
    connect(unitList, &QListWidget::currentRowChanged, this, &MainWindow::handleUnitConversion);
}

void MainWindow::setupStyles() {
    // Main window styling
    setStyleSheet(
        "QMainWindow { background-color: #f5f5f5; }"
        "QPushButton { background-color: #e0e0e0; border: 1px solid #ccc; border-radius: 8px; padding: 10px; }"
        "QPushButton:hover { background-color: #d0d0d0; }"
        "QPushButton:pressed { background-color: #c0c0c0; }"
        "QLineEdit { background-color: #ffffff; border: 1px solid #aaa; border-radius: 8px; padding: 5px; }"
        "QListWidget { background-color: #333333; color: #ffffff; border: none; }"
        "QListWidget::item { padding: 10px; }"
        "QListWidget::item:selected { background-color: #555555; }"
        "QComboBox { border: 1px solid #ccc; border-radius: 5px; padding: 5px; background-color: white; }"
        "QComboBox::drop-down { border: none; }"
        "QGroupBox { border: 1px solid #ccc; border-radius: 8px; margin-top: 10px; padding: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top center; padding: 0 3px; background-color: #f5f5f5; }"
        );

    // Drawer styling
    drawer->setStyleSheet(
        "QWidget { background-color: #333333; }"
        "QListWidget { background-color: #333333; color: #ffffff; border: none; }"
        "QListWidget::item { padding: 10px; }"
        "QListWidget::item:selected { background-color: #555555; }"
        );
}

MainWindow::~MainWindow()
{
}

void MainWindow::toggleDrawer() {
    QPropertyAnimation *animation = new QPropertyAnimation(drawer, "maximumWidth");
    animation->setDuration(300);
    if (drawer->width() == 0) {
        animation->setStartValue(0);
        animation->setEndValue(200); // Max width when open
    } else {
        animation->setStartValue(200);
        animation->setEndValue(0); // Min width when closed
    }
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void MainWindow::handleDigit() {
    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    QString digit = clickedButton->text();

    if (waitingForOperand) {
        display->setText(digit);
        waitingForOperand = false;
        hasDecimal = false;
    } else {
        display->setText(display->text() + digit);
    }
}

void MainWindow::handleDot() {
    if (waitingForOperand) {
        display->setText("0.");
        waitingForOperand = false;
        hasDecimal = true;
    } else if (!hasDecimal) {
        display->setText(display->text() + ".");
        hasDecimal = true;
    }
}

void MainWindow::handleSign() {
    QString text = display->text();
    double val = text.toDouble();
    display->setText(QString::number(-val));
}


void MainWindow::handleOperation() {
    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    QString operation = clickedButton->text();

    double currentValue = display->text().toDouble();

    if (!pendingOp.isEmpty() && !waitingForOperand) {
        if (!calculate(result, currentValue, pendingOp)) {
            display->setText("Error");
            waitingForOperand = true;
            return;
        }
        display->setText(QString::number(result));
    } else {
        result = currentValue;
    }

    pendingOp = operation;
    waitingForOperand = true;
    hasDecimal = false;
}

void MainWindow::handleClear() {
    display->setText("0");
    result = 0;
    pendingOp.clear();
    waitingForOperand = true;
    hasDecimal = false;
}

void MainWindow::handleBackspace() {
    QString text = display->text();
    text.chop(1);
    if (text.isEmpty() || text == "-") {
        text = "0";
        waitingForOperand = true;
    }
    if (!text.contains('.')) {
        hasDecimal = false;
    }
    display->setText(text);
}

void MainWindow::handleEquals() {
    double currentValue = display->text().toDouble();
    if (!pendingOp.isEmpty() && !waitingForOperand) {
        if (!calculate(result, currentValue, pendingOp)) {
            display->setText("Error");
        } else {
            display->setText(QString::number(result));
        }
    }
    pendingOp.clear();
    waitingForOperand = true;
    hasDecimal = false;
}

bool MainWindow::calculate(double operand1, double operand2, const QString &operation) {
    if (operation == "+") {
        result = operand1 + operand2;
    } else if (operation == "-") {
        result = operand1 - operand2;
    } else if (operation == "*") {
        result = operand1 * operand2;
    } else if (operation == "/") {
        if (operand2 == 0.0) {
            return false; // Division by zero
        }
        result = operand1 / operand2;
    } else if (operation == "%") {
        result = fmod(operand1, operand2);
    }
    return true;
}

void MainWindow::handleUnitConversion(int index) {
    // The first two items are calculator modes, not unit conversions
    if (index == 0) { // Basic Calculator
        stack->setCurrentIndex(0);
    } else if (index == 1) { // Scientific Calculator (placeholder)
        // You can add a scientific calculator page here later
        stack->setCurrentIndex(0); // For now, revert to basic
    }
    else {
        stack->setCurrentIndex(index);
    }
}

QWidget* MainWindow::createConversionPage(const QString &title, const QStringList &units, int conversionType) {
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 20, 20, 20); // Add some padding

    QGroupBox *groupBox = new QGroupBox(title, page);
    QVBoxLayout *groupBoxLayout = new QVBoxLayout(groupBox);
    groupBox->setStyleSheet("QGroupBox { font-weight: bold; font-size: 18px; }");

    QLabel *fromLabel = new QLabel("From:", groupBox);
    QComboBox *fromUnit = new QComboBox(groupBox);
    fromUnit->addItems(units);
    fromUnit->setStyleSheet("QComboBox { font-size: 16px; }");

    QLabel *toLabel = new QLabel("To:", groupBox);
    QComboBox *toUnit = new QComboBox(groupBox);
    toUnit->addItems(units);
    toUnit->setStyleSheet("QComboBox { font-size: 16px; }");

    QLabel *fromValueLabel = new QLabel("Value:", groupBox);
    QLineEdit *fromValue = new QLineEdit(groupBox);
    fromValue->setPlaceholderText("Enter value");
    fromValue->setStyleSheet("QLineEdit { font-size: 16px; padding: 5px; }");

    QLabel *toValueLabel = new QLabel("Result:", groupBox);
    QLineEdit *toValue = new QLineEdit(groupBox);
    toValue->setReadOnly(true);
    toValue->setStyleSheet("QLineEdit { font-size: 16px; padding: 5px; background-color: #f0f0f0; }");

    QPushButton *convertButton = new QPushButton("Convert", groupBox);
    convertButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; color: white; border: none; border-radius: 8px; padding: 10px 20px; font-size: 16px; }"
        "QPushButton:hover { background-color: #45a049; }"
        );

    QFormLayout *formLayout = new QFormLayout();
    formLayout->addRow(fromLabel, fromUnit);
    formLayout->addRow(toLabel, toUnit);
    formLayout->addRow(fromValueLabel, fromValue);
    formLayout->addRow(toValueLabel, toValue);

    groupBoxLayout->addLayout(formLayout);
    groupBoxLayout->addWidget(convertButton);
    groupBox->setLayout(groupBoxLayout);

    layout->addWidget(groupBox);
    layout->addStretch(); // Push group box to top

    // Connect the convert button to a lambda function that calls handleConversion with the conversionType
    // This lambda captures the necessary QComboBox and QLineEdit pointers
    connect(convertButton, &QPushButton::clicked, this, [=]() {
        bool ok;
        double input = fromValue->text().toDouble(&ok);
        if (!ok) {
            toValue->setText("Invalid input");
            return;
        }

        double result = convertUnits(
            input,
            fromUnit->currentText(),
            toUnit->currentText(),
            conversionType
            );

        toValue->setText(QString::number(result, 'f', 6));
    });

    return page;
}

double MainWindow::convertUnits(double value, const QString &from, const QString &to, int conversionType) {
    // Implement conversion logic based on conversionType
    // 1: Length, 2: Volume, 3: Currency, 4: Temperature, 5: Weight, 6: Area, 7: Data, 8: Speed, 9: Time
    double baseValue = value; // Convert to a common base unit first

    // Convert 'from' unit to a common base unit
    if (conversionType == 1) { // Length
        if (from == "Kilometers") baseValue = value * 1000; // to meters
        else if (from == "Miles") baseValue = value / M_TO_FT * 0.3048; // miles to meters
        else if (from == "Centimeters") baseValue = value * 0.01; // to meters
        else if (from == "Feet") baseValue = value * 0.3048; // to meters
        else if (from == "Inches") baseValue = value * 0.0254; // to meters
        // if "Meters", already in base unit
    } else if (conversionType == 2) { // Volume
        if (from == "Milliliters") baseValue = value * 0.001; // to liters
        else if (from == "Gallons") baseValue = value / LITER_TO_GALLON; // to liters
        else if (from == "Cubic Feet") baseValue = value * 28.3168; // to liters
        else if (from == "Cubic Inches") baseValue = value * 0.0163871; // to liters
        // if "Liters", already in base unit
    } else if (conversionType == 3) { // Currency (USD as base) - simplified example, actual rates need fetching
        if (from == "EUR") baseValue = value * 1.08; // Example rate
        else if (from == "GBP") baseValue = value * 1.27; // Example rate
        else if (from == "JPY") baseValue = value * 0.0067; // Example rate
        else if (from == "CAD") baseValue = value * 0.73; // Example rate
        // if "USD", already in base unit
    } else if (conversionType == 4) { // Temperature (Celsius as base)
        if (from == "Fahrenheit") baseValue = (value - 32) * 5 / 9;
        else if (from == "Kelvin") baseValue = value - 273.15;
        // if "Celsius", already in base unit
    } else if (conversionType == 5) { // Weight (Kilograms as base)
        if (from == "Grams") baseValue = value * 0.001; // to kg
        else if (from == "Milligrams") baseValue = value * 0.000001; // to kg
        else if (from == "Pounds") baseValue = value / KG_TO_LB; // to kg
        else if (from == "Ounces") baseValue = value / GRAM_TO_OZ * 0.001; // to kg
        // if "Kilograms", already in base unit
    } else if (conversionType == 6) { // Area (Square Meters as base) - New
        if (from == "Square Kilometers") baseValue = value * 1000000;
        else if (from == "Square Miles") baseValue = value * 2589988.11;
        else if (from == "Square Feet") baseValue = value * 0.092903;
        else if (from == "Square Inches") baseValue = value * 0.00064516;
        else if (from == "Acres") baseValue = value * 4046.86;
    } else if (conversionType == 7) { // Data (Bytes as base) - New
        if (from == "Kilobytes") baseValue = value * 1024;
        else if (from == "Megabytes") baseValue = value * 1024 * 1024;
        else if (from == "Gigabytes") baseValue = value * 1024 * 1024 * 1024;
        else if (from == "Terabytes") baseValue = value * 1024 * 1024 * 1024 * 1024;
        else if (from == "Bits") baseValue = value * 0.125;
    } else if (conversionType == 8) { // Speed (Meters/second as base) - New
        if (from == "Kilometers/hour") baseValue = value * 1000 / 3600;
        else if (from == "Miles/hour") baseValue = value * 1609.34 / 3600;
        else if (from == "Knots") baseValue = value * 0.514444;
    } else if (conversionType == 9) { // Time (Seconds as base) - New
        if (from == "Minutes") baseValue = value * 60;
        else if (from == "Hours") baseValue = value * 3600;
        else if (from == "Days") baseValue = value * 86400;
        else if (from == "Weeks") baseValue = value * 604800;
    }


    // Convert from base unit to 'to' unit
    double convertedValue = baseValue;
    if (conversionType == 1) { // Length
        if (to == "Kilometers") convertedValue = baseValue * 0.001;
        else if (to == "Miles") convertedValue = baseValue * M_TO_FT / 0.3048; // meters to miles
        else if (to == "Centimeters") convertedValue = baseValue * 100;
        else if (to == "Feet") convertedValue = baseValue / 0.3048;
        else if (to == "Inches") convertedValue = baseValue / 0.0254;
        // if "Meters", already converted
    } else if (conversionType == 2) { // Volume
        if (to == "Milliliters") convertedValue = baseValue * 1000;
        else if (to == "Gallons") convertedValue = baseValue * LITER_TO_GALLON;
        else if (to == "Cubic Feet") convertedValue = baseValue / 28.3168;
        else if (to == "Cubic Inches") convertedValue = baseValue / 0.0163871;
        // if "Liters", already converted
    } else if (conversionType == 3) { // Currency
        if (to == "EUR") convertedValue = baseValue / 1.08;
        else if (to == "GBP") convertedValue = baseValue / 1.27;
        else if (to == "JPY") convertedValue = baseValue / 0.0067;
        else if (to == "CAD") convertedValue = baseValue / 0.73;
        // if "USD", already converted
    } else if (conversionType == 4) { // Temperature
        if (to == "Fahrenheit") convertedValue = (baseValue * 9 / 5) + 32;
        else if (to == "Kelvin") convertedValue = baseValue + 273.15;
        // if "Celsius", already converted
    } else if (conversionType == 5) { // Weight
        if (to == "Grams") convertedValue = baseValue * 1000;
        else if (to == "Milligrams") convertedValue = baseValue * 1000000;
        else if (to == "Pounds") convertedValue = baseValue * KG_TO_LB;
        else if (to == "Ounces") convertedValue = baseValue * GRAM_TO_OZ / 0.001;
        // if "Kilograms", already converted
    } else if (conversionType == 6) { // Area (Square Meters as base) - New
        if (to == "Square Kilometers") convertedValue = baseValue * 0.000001;
        else if (to == "Square Miles") convertedValue = baseValue / 2589988.11;
        else if (to == "Square Feet") convertedValue = baseValue / 0.092903;
        else if (to == "Square Inches") convertedValue = baseValue / 0.00064516;
        else if (to == "Acres") convertedValue = baseValue / 4046.86;
    } else if (conversionType == 7) { // Data (Bytes as base) - New
        if (to == "Kilobytes") convertedValue = baseValue / 1024;
        else if (to == "Megabytes") convertedValue = baseValue / (1024 * 1024);
        else if (to == "Gigabytes") convertedValue = baseValue / (1024 * 1024 * 1024);
        else if (to == "Terabytes") convertedValue = baseValue / (1024 * 1024 * 1024 * 1024);
        else if (to == "Bits") convertedValue = baseValue / 0.125;
    } else if (conversionType == 8) { // Speed (Meters/second as base) - New
        if (to == "Kilometers/hour") convertedValue = baseValue * 3600 / 1000;
        else if (to == "Miles/hour") convertedValue = baseValue * 3600 / 1609.34;
        else if (to == "Knots") convertedValue = baseValue / 0.514444;
    } else if (conversionType == 9) { // Time (Seconds as base) - New
        if (to == "Minutes") convertedValue = baseValue / 60;
        else if (to == "Hours") convertedValue = baseValue / 3600;
        else if (to == "Days") convertedValue = baseValue / 86400;
        else if (to == "Weeks") convertedValue = baseValue / 604800;
    }

    return convertedValue;
}

// Definition for the new handleConversion method
void MainWindow::handleConversion() {
    // This method is now handled directly by the lambda in createConversionPage,
    // so this specific slot might not be directly connected to any signal.
    // However, for completeness and to resolve the undefined reference,
    // we provide an empty implementation. If you intended for a direct
    // signal-slot connection to this, you'd add the logic here.
    qDebug() << "handleConversion called (likely via a lambda connection now)";
}

void MainWindow::setupUnitConversions() {
    // Length conversion
    stack->addWidget(createConversionPage("Length",
                                          {"Kilometers", "Meters", "Centimeters", "Miles", "Feet", "Inches"}, 1));

    // Volume conversion
    stack->addWidget(createConversionPage("Volume",
                                          {"Liters", "Milliliters", "Gallons", "Cubic Feet", "Cubic Inches"}, 2));

    // Currency conversion
    stack->addWidget(createConversionPage("Currency",
                                          {"USD", "EUR", "GBP", "JPY", "CAD"}, 3));

    // Temperature conversion
    stack->addWidget(createConversionPage("Temperature",
                                          {"Celsius", "Fahrenheit", "Kelvin"}, 4));

    // Weight conversion
    stack->addWidget(createConversionPage("Weight",
                                          {"Kilograms", "Grams", "Milligrams", "Pounds", "Ounces"}, 5));

    // Area conversion
    stack->addWidget(createConversionPage("Area",
                                          {"Square Meters", "Square Kilometers", "Square Miles", "Square Feet", "Square Inches", "Acres"}, 6));

    // Data conversion
    stack->addWidget(createConversionPage("Data",
                                          {"Bytes", "Kilobytes", "Megabytes", "Gigabytes", "Terabytes", "Bits"}, 7));

    // Speed conversion
    stack->addWidget(createConversionPage("Speed",
                                          {"Meters/second", "Kilometers/hour", "Miles/hour", "Knots"}, 8));

    // Time conversion
    stack->addWidget(createConversionPage("Time",
                                          {"Seconds", "Minutes", "Hours", "Days", "Weeks"}, 9));
}
