#include "MainWindow.h"

#include <QApplication>
#include <QStatusBar>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QDateTime>
#include <QSplitter>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    qRegisterMetaType<std::vector<Station>>("std::vector<Station>");
    qRegisterMetaType<std::vector<Sensor>>("std::vector<Sensor>");
    qRegisterMetaType<SensorData>("SensorData");

    setWindowTitle("Monitor Jakości Powietrza w Polsce");
    setMinimumSize(1280, 720);
    buildUi();

    m_thread = new QThread(this);
    m_worker = new DataWorker();
    m_worker->moveToThread(m_thread);

    //nadawca | sygnal | odbiorca | slot
    connect(this,     &MainWindow::requestStations,    m_worker, &DataWorker::loadStations);
    connect(this,     &MainWindow::requestSensors,     m_worker, &DataWorker::loadSensors);
    connect(this,     &MainWindow::requestMeasurements,m_worker, &DataWorker::loadMeasurements);
    connect(m_worker, &DataWorker::stationsReady,      this,     &MainWindow::onStationsReady);
    connect(m_worker, &DataWorker::sensorsReady,       this,     &MainWindow::onSensorsReady);
    connect(m_worker, &DataWorker::measurementsReady,  this,     &MainWindow::onMeasurementsReady);
    connect(m_worker, &DataWorker::errorOccurred,      this,     &MainWindow::onWorkerError);
    connect(m_thread, &QThread::finished,              m_worker, &QObject::deleteLater);

    m_thread->start();
}

MainWindow::~MainWindow() {
    m_thread->quit();
    m_thread->wait();
}

void MainWindow::buildUi() {
    auto* central = new QWidget(this);
    setCentralWidget(central);
    auto* root = new QHBoxLayout(central);
    root->setContentsMargins(6, 6, 6, 6);
    root->setSpacing(6);

    auto* leftGroup = new QGroupBox("Stacje pomiarowe");
    leftGroup->setMinimumWidth(340);
    leftGroup->setMaximumWidth(420);
    auto* leftLayout = new QVBoxLayout(leftGroup);

    auto* filterRow = new QHBoxLayout();
    m_filterEdit = new QLineEdit();
    m_filterEdit->setPlaceholderText("Filtruj po miejscowości…");
    auto* loadBtn = new QPushButton("Załaduj stacje");
    filterRow->addWidget(m_filterEdit);
    filterRow->addWidget(loadBtn);
    leftLayout->addLayout(filterRow);

    m_tabs = new QTabWidget();

    auto* tableTab = new QWidget();
    auto* tableLayout = new QVBoxLayout(tableTab);
    tableLayout->setContentsMargins(0, 4, 0, 0);
    m_stationsTable = new QTableWidget(0, 3);
    m_stationsTable->setHorizontalHeaderLabels({"ID", "Nazwa stacji", "Miejscowość"});
    m_stationsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_stationsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_stationsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_stationsTable->setAlternatingRowColors(true);
    m_stationsTable->verticalHeader()->hide();
    m_stationsTable->setColumnWidth(0, 45);
    m_stationsTable->setColumnWidth(2, 110);
    tableLayout->addWidget(m_stationsTable);

    m_map = new MapWidget();

    m_tabs->addTab(tableTab, "Lista");
    m_tabs->addTab(m_map,    "Mapa");
    leftLayout->addWidget(m_tabs);

    auto* midGroup = new QGroupBox("Czujniki");
    midGroup->setMinimumWidth(190);
    midGroup->setMaximumWidth(250);
    auto* midLayout = new QVBoxLayout(midGroup);
    m_stationLabel = new QLabel("Wybierz stację.");
    m_stationLabel->setWordWrap(true);
    m_stationLabel->setStyleSheet("color:gray; font-style:italic;");
    midLayout->addWidget(m_stationLabel);
    m_sensorsList = new QListWidget();
    midLayout->addWidget(m_sensorsList);

    auto* rightGroup = new QGroupBox("Dane i wykres");
    auto* rightLayout = new QVBoxLayout(rightGroup);

    auto* controlRow = new QHBoxLayout();
    controlRow->addWidget(new QLabel("Okres:"));
    m_periodCombo = new QComboBox();
    m_periodCombo->addItem("Ostatnie 24h",        1);
    m_periodCombo->addItem("Ostatnie 3 dni",      3);
    m_periodCombo->addItem("Ostatni tydzień",     7);
    m_periodCombo->addItem("Ostatnie 2 tygodnie", 14);
    m_periodCombo->addItem("Wszystkie dane",      0);
    m_periodCombo->setCurrentIndex(2);
    controlRow->addWidget(m_periodCombo);
    controlRow->addStretch();
    m_refreshBtn = new QPushButton("Odśwież z sieci");
    m_refreshBtn->setEnabled(false);
    controlRow->addWidget(m_refreshBtn);
    rightLayout->addLayout(controlRow);

    auto* chartObj = new QChart();
    chartObj->setTitle("Wybierz czujnik");
    chartObj->legend()->hide();
    chartObj->setAnimationOptions(QChart::SeriesAnimations);
    m_chart = new QChartView(chartObj);
    m_chart->setRenderHint(QPainter::Antialiasing);
    m_chart->setMinimumHeight(280);
    rightLayout->addWidget(m_chart, 1);

    auto* statsGroup = new QGroupBox("Analiza");
    auto* statsRow   = new QHBoxLayout(statsGroup);
    auto mkLbl = [](const QString& t) {
        auto* l = new QLabel(t + "\n–");
        l->setAlignment(Qt::AlignCenter);
        l->setStyleSheet("border:1px solid #ccc; border-radius:4px; padding:5px; min-width:110px;");
        return l;
    };
    m_lblMin   = mkLbl("Minimum");
    m_lblMax   = mkLbl("Maksimum");
    m_lblAvg   = mkLbl("Średnia");
    m_lblTrend = mkLbl("Trend");
    statsRow->addWidget(m_lblMin);
    statsRow->addWidget(m_lblMax);
    statsRow->addWidget(m_lblAvg);
    statsRow->addWidget(m_lblTrend);
    rightLayout->addWidget(statsGroup);

    root->addWidget(leftGroup);
    root->addWidget(midGroup);
    root->addWidget(rightGroup, 1);

    m_lblOffline = new QLabel("⚠ Tryb offline – dane historyczne");
    m_lblOffline->setStyleSheet("color:orange; font-weight:bold; padding:3px;");
    m_lblOffline->hide();
    statusBar()->addPermanentWidget(m_lblOffline);
    statusBar()->showMessage("Kliknij 'Załaduj stacje' aby rozpocząć.");


    connect(loadBtn,         &QPushButton::clicked,                    this, &MainWindow::onLoadClicked);
    connect(m_filterEdit,    &QLineEdit::textChanged,                  this, &MainWindow::onFilterChanged);
    connect(m_stationsTable, &QTableWidget::cellClicked,               this, &MainWindow::onStationRowClicked);
    connect(m_map,           &MapWidget::stationClicked,               this, &MainWindow::onMapStationClicked);
    connect(m_sensorsList,   &QListWidget::itemClicked,                this, &MainWindow::onSensorItemClicked);
    connect(m_periodCombo,   QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onPeriodChanged);
    connect(m_refreshBtn,    &QPushButton::clicked,                    this, &MainWindow::onRefreshClicked);
}

void MainWindow::onLoadClicked() {
    setBusy(true);
    statusBar()->showMessage("Ładowanie stacji…");
    emit requestStations(false);
}

void MainWindow::onStationsReady(std::vector<Station> stations, bool offline) {
    m_stations = stations;
    fillStationsTable(m_stations);
    m_map->showStations(m_stations);
    setBusy(false);
    if (offline) { m_lblOffline->show(); statusBar()->showMessage("Tryb offline."); }
    else { m_lblOffline->hide(); statusBar()->showMessage(QString("Załadowano %1 stacji.").arg(m_stations.size())); }
}

void MainWindow::onSensorsReady(std::vector<Sensor> sensors, bool offline) {
    m_sensors = sensors;
    fillSensorsList(m_sensors);
    setBusy(false);
    if (offline) {
        m_lblOffline->show();
    } else {
        m_lblOffline->hide();
    }
    statusBar()->showMessage(QString("Czujniki: %1").arg(m_sensors.size()));
}

void MainWindow::onMeasurementsReady(SensorData data, bool offline) {
    m_sensorData = data;
    int days = m_periodCombo->currentData().toInt();
    showData(m_sensorData, days);
    setBusy(false);
    if (offline) {
        m_lblOffline->show();
    } else {
        m_lblOffline->hide();
    }
    statusBar()->showMessage(QString("Pomiary: %1").arg(m_sensorData.measurements.size()));
}

void MainWindow::onWorkerError(QString msg) {
    setBusy(false);
    QMessageBox::warning(this, "Błąd", msg);
    statusBar()->showMessage("Błąd.");
}

void MainWindow::fillStationsTable(const std::vector<Station>& stations) {
    QString filter = m_filterEdit->text().trimmed().toLower();
    m_stationsTable->setRowCount(0);
    for (const auto& s : stations) {
        QString city = QString::fromStdString(s.city);
        if (!filter.isEmpty()) {
            QString cityNorm = city.toLower().normalized(QString::NormalizationForm_D)
                .remove(QRegularExpression("[^a-z0-9 -]"));
            QString filterNorm = filter.toLower().normalized(QString::NormalizationForm_D)
                .remove(QRegularExpression("[^a-z0-9 -]"));
            if (!cityNorm.contains(filterNorm)) continue;
        }
        int row = m_stationsTable->rowCount();
        m_stationsTable->insertRow(row);
        auto* idItem = new QTableWidgetItem(QString::number(s.id));
        idItem->setData(Qt::UserRole, s.id);
        m_stationsTable->setItem(row, 0, idItem);
        m_stationsTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(s.name)));
        m_stationsTable->setItem(row, 2, new QTableWidgetItem(city));
    }
    m_stationsTable->sortItems(2);
}

void MainWindow::onFilterChanged(const QString&) {
    if (!m_stations.empty()) fillStationsTable(m_stations);
}

void MainWindow::onStationRowClicked(int row, int) {
    auto* item = m_stationsTable->item(row, 0);
    if (!item) return;
    m_stationId = item->data(Qt::UserRole).toInt();
    m_stationLabel->setText(QString("<b>%1</b><br>%2<br><i>ID: %3</i>")
        .arg(m_stationsTable->item(row,1)->text())
        .arg(m_stationsTable->item(row,2)->text())
        .arg(m_stationId));
    m_stationLabel->setStyleSheet("");
    setBusy(true);
    statusBar()->showMessage("Ładowanie czujników…");
    emit requestSensors(m_stationId, false);
}

void MainWindow::onMapStationClicked(int id) {
    for (int row = 0; row < m_stationsTable->rowCount(); ++row) {
        auto* item = m_stationsTable->item(row, 0);
        if (item && item->data(Qt::UserRole).toInt() == id) {
            m_stationsTable->selectRow(row);
            onStationRowClicked(row, 0);
            return;
        }
    }
}

void MainWindow::fillSensorsList(const std::vector<Sensor>& sensors) {
    m_sensorsList->clear();
    for (const auto& s : sensors) {
        auto* item = new QListWidgetItem(
            QString("%1 (%2)").arg(QString::fromStdString(s.paramName))
                              .arg(QString::fromStdString(s.paramFormula)));
        item->setData(Qt::UserRole, s.id);
        m_sensorsList->addItem(item);
    }
}

void MainWindow::onSensorItemClicked(QListWidgetItem* item) {
    if (!item) return;
    m_sensorId = item->data(Qt::UserRole).toInt();
    m_refreshBtn->setEnabled(true);
    setBusy(true);
    statusBar()->showMessage("Pobieranie danych…");
    emit requestMeasurements(m_sensorId, false);
}

void MainWindow::onPeriodChanged(int) {
    if (m_sensorId < 0 || m_sensorData.measurements.empty()) return;
    showData(m_sensorData, m_periodCombo->currentData().toInt());
}

void MainWindow::onRefreshClicked() {
    if (m_sensorId < 0) return;
    setBusy(true);
    statusBar()->showMessage("Odświeżanie z sieci…");
    emit requestMeasurements(m_sensorId, true);
}

void MainWindow::showData(const SensorData& data, int days) {
    auto filtered = days > 0
        ? m_analyzer.filterByDays(data.measurements, days)
        : data.measurements;
    updateChart(filtered);
    updateStats(filtered);
}

void MainWindow::updateChart(const std::vector<Measurement>& ms) {
    auto* series = new QLineSeries();
    for (const auto& m : ms) {
        if (!m.value.has_value() || m.date.size() < 10) continue;
        QDateTime dt = QDateTime::fromString(QString::fromStdString(m.date), "yyyy-MM-dd HH:mm:ss");
        if (!dt.isValid())
            dt = QDateTime::fromString(QString::fromStdString(m.date).left(16), "yyyy-MM-dd HH:mm");
        if (dt.isValid())
            series->append(dt.toMSecsSinceEpoch(), m.value.value());
    }

    auto* chart = new QChart();
    chart->addSeries(series);
    chart->legend()->hide();
    chart->setAnimationOptions(QChart::SeriesAnimations);

    for (const auto& s : m_sensors) {
        if (s.id == m_sensorId) {
            chart->setTitle(QString::fromStdString(s.paramName + " [" + s.paramFormula + "]"));
            break;
        }
    }

    if (series->count() > 0) {
        auto* axX = new QDateTimeAxis();
        axX->setFormat("dd.MM HH:mm");
        chart->addAxis(axX, Qt::AlignBottom);
        series->attachAxis(axX);
        auto* axY = new QValueAxis();
        axY->setTitleText("µg/m³");
        chart->addAxis(axY, Qt::AlignLeft);
        series->attachAxis(axY);
    } else {
        chart->setTitle("Brak danych w wybranym okresie");
    }
    m_chart->setChart(chart);
}

void MainWindow::updateStats(const std::vector<Measurement>& ms) {
    auto r = m_analyzer.analyze(ms);
    auto fmt = [](std::optional<double> v, const std::string& d) {
        if (!v) return QString("–");
        return QString("%1 µg/m³\n%2").arg(v.value(), 0, 'f', 2)
                                      .arg(QString::fromStdString(d).left(16));
    };
    m_lblMin->setText("Minimum\n"  + fmt(r.minValue, r.minDate));
    m_lblMax->setText("Maksimum\n" + fmt(r.maxValue, r.maxDate));
    m_lblAvg->setText(r.average ? QString("Średnia\n%1 µg/m³").arg(r.average.value(), 0,'f',2) : "Średnia\n–");
    m_lblTrend->setText("Trend\n" + QString::fromStdString(r.trend));
}

void MainWindow::setBusy(bool busy) {
    if (busy) QApplication::setOverrideCursor(Qt::WaitCursor);
    else      QApplication::restoreOverrideCursor();
}
