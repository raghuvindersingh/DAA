#pragma once
#include <QMainWindow>
#include <QVector>
#include <QString>
#include <QStringList>
#include <QPair>
#include "engine.hpp"

class QStackedWidget;
class QPushButton;
class QLabel;
class QTableWidget;
class QComboBox;
class QLineEdit;
class QSpinBox;
class QCheckBox;
class QPlainTextEdit;
class QTextEdit;
class QTimer;
class QWidget;
class BarChart;
class FloorCanvas;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent=nullptr);
private:
    restaurant::Engine engine_;
    QTimer* timer_=nullptr;
    QStackedWidget* pages_=nullptr;
    QVector<QPushButton*> nav_;
    QLabel *pageTitle_=nullptr,*pageSubtitle_=nullptr,*clock_=nullptr,*scenarioTag_=nullptr;
    QPushButton *runButton_=nullptr;
    QLabel *metricReservations_=nullptr,*metricTables_=nullptr,*metricWait_=nullptr,*metricOrders_=nullptr;
    QLabel *summaryText_=nullptr,*routeInfo_=nullptr,*reportNote_=nullptr,*algoHint_=nullptr;
    QTableWidget *resTable_=nullptr,*tableDetail_=nullptr,*ordersTable_=nullptr,*compareTable_=nullptr,*benchmarkTable_=nullptr;
    QLineEdit *guestInput_=nullptr,*dishInput_=nullptr,*algoInput_=nullptr,*algoSearch_=nullptr;
    QSpinBox *guestsInput_=nullptr,*arrivalInput_=nullptr,*durationInput_=nullptr,*prepInput_=nullptr,*priorityInput_=nullptr,*benchmarkSize_=nullptr;
    QCheckBox* vipInput_=nullptr;
    QComboBox *scenarioInput_=nullptr,*orderReservation_=nullptr,*kitchenPolicy_=nullptr,*seatPolicy_=nullptr,*algorithmInput_=nullptr,*benchmarkInput_=nullptr,*routeInput_=nullptr;
    QTextEdit *algorithmOutput_=nullptr;
    QPlainTextEdit* log_=nullptr;
    BarChart *dashboardChart_=nullptr,*benchmarkChart_=nullptr;
    FloorCanvas* floor_=nullptr;
    QStringList logLines_;
    int previousResCount_=0;
    QWidget* createDashboard();
    QWidget* createReservations();
    QWidget* createFloor();
    QWidget* createKitchen();
    QWidget* createAlgorithms();
    QWidget* createBenchmark();
    QWidget* createReport();
    QWidget* createGuide();
    void changePage(int index);
    void refresh();
    void refreshReservations();
    void refreshKitchen();
    void refreshFloor();
    void refreshDashboard();
    void refreshReport();
    void appendLog(const QString& message);
    void advance(int amount);
    void resetScenario();
    void runAlgorithm();
    void runBenchmarks();
    void generateReport();
    void saveSession();
    void loadSession();
    void importCSV();
    void exportCSV();
    static QString qtime(int minute);
};
