#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QListWidget>
#include <QPropertyAnimation>
#include <QHash>
#include <QComboBox>
#include <QLabel>
#include <QGroupBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void toggleDrawer();
    void handleOperation();
    void handleClear();
    void handleBackspace();
    void handleEquals();
    void handleUnitConversion(int index);
    void handleDigit();
    void handleDot();
    void handleSign();
    void handleConversion();

private:
    void setupUI();
    void setupDrawer();
    void setupCalculator();
    void setupUnitConversions();
    void setupConnections();
    void setupStyles();
    // void createLengthPage();
    // void createVolumePage();
    // void createCurrencyPage();
    // void createTemperaturePage();
    // void createWeightPage();
    QWidget* createConversionPage(const QString &title, const QStringList &units, int conversionType);
    bool calculate(double operand1, double operand2, const QString &operation);
    double convertUnits(double value, const QString &from, const QString &to, int conversionType);

    // UI Elements
    QWidget *centralWidget;
    QHBoxLayout *mainLayout;
    QVBoxLayout *drawerLayout;
    QVBoxLayout *contentLayout;
    QWidget *drawer;
    QListWidget *unitList;
    QStackedWidget *stack;
    QLineEdit *display;

    QPushButton *menuButton;
    QList<QPushButton*> digitButtons;
    QHash<QString, QPushButton*> opButtons;

    // State
    QString currentInput;
    QString pendingOp;
    double result;
    bool waitingForOperand;
    bool hasDecimal;

    // Animation
    QPropertyAnimation *drawerAnimation;
};

#endif // MAINWINDOW_H
