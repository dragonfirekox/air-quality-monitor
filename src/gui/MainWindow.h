#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QTabWidget>
#include <QThread>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>

#include "models/DataModels.h"
#include "logic/DataAnalyzer.h"
#include "worker/DataWorker.h"
#include "gui/MapWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

signals:
    void requestStations(bool forceRefresh);
    void requestSensors(int stationId, bool forceRefresh);
    void requestMeasurements(int sensorId, bool forceRefresh);

private slots:
    void onLoadClicked();
    void onStationsReady(std::vector<Station> stations, bool offline);
    void onSensorsReady(std::vector<Sensor> sensors, bool offline);
    void onMeasurementsReady(SensorData data, bool offline);
    void onWorkerError(QString msg);

    void onStationRowClicked(int row, int col);
    void onMapStationClicked(int id);
    void onSensorItemClicked(QListWidgetItem* item);
    void onPeriodChanged(int index);
    void onRefreshClicked();
    void onFilterChanged(const QString& text);

private:
    void buildUi();
    void fillStationsTable(const std::vector<Station>& stations);
    void fillSensorsList(const std::vector<Sensor>& sensors);
    void showData(const SensorData& data, int days);
    void updateChart(const std::vector<Measurement>& ms);
    void updateStats(const std::vector<Measurement>& ms);
    void setBusy(bool busy);

    QThread*    m_thread = nullptr;
    DataWorker* m_worker = nullptr;
    DataAnalyzer m_analyzer;

    std::vector<Station> m_stations;
    std::vector<Sensor>  m_sensors;
    SensorData           m_sensorData;
    int m_stationId = -1;
    int m_sensorId  = -1;

    QTabWidget*   m_tabs          = nullptr;
    QTableWidget* m_stationsTable = nullptr;
    QLineEdit*    m_filterEdit    = nullptr;
    QListWidget*  m_sensorsList   = nullptr;
    QLabel*       m_stationLabel  = nullptr;
    MapWidget*    m_map           = nullptr;

    QChartView*  m_chart        = nullptr;
    QComboBox*   m_periodCombo  = nullptr;
    QPushButton* m_refreshBtn   = nullptr;

    QLabel* m_lblMin   = nullptr;
    QLabel* m_lblMax   = nullptr;
    QLabel* m_lblAvg   = nullptr;
    QLabel* m_lblTrend = nullptr;
    QLabel* m_lblOffline = nullptr;
};
