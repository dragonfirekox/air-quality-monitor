#include "DataWorker.h"
#include <stdexcept>

DataWorker::DataWorker(QObject* parent) : QObject(parent) {}

void DataWorker::loadStations(bool forceRefresh) {
    try {
        auto data = m_manager.getStations(forceRefresh);
        emit stationsReady(data, m_manager.isOffline());
    } catch (const std::exception& e) {
        emit errorOccurred(QString::fromStdString(e.what()));
    }
}

void DataWorker::loadSensors(int stationId, bool forceRefresh) {
    try {
        auto data = m_manager.getSensors(stationId, forceRefresh);
        emit sensorsReady(data, m_manager.isOffline());
    } catch (const std::exception& e) {
        emit errorOccurred(QString::fromStdString(e.what()));
    }
}

void DataWorker::loadMeasurements(int sensorId, bool forceRefresh) {
    try {
        auto data = m_manager.getMeasurements(sensorId, forceRefresh);
        emit measurementsReady(data, m_manager.isOffline());
    } catch (const std::exception& e) {
        emit errorOccurred(QString::fromStdString(e.what()));
    }
}
