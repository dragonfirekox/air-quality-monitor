#include "DataManager.h"
#include <stdexcept>

DataManager::DataManager() : m_db("./aqm_data") {}

std::vector<Station> DataManager::getStations(bool forceRefresh) {
    if (!forceRefresh && m_db.stationsExist()) {
        return m_db.loadStations();
    }
    try {
        auto data = m_api.fetchAllStations();
        m_db.saveStations(data);
        m_offline = false;
        return data;
    } catch (...) {
        m_offline = true;
        if (m_db.stationsExist()) return m_db.loadStations();
        throw std::runtime_error("Brak internetu i brak danych lokalnych dla stacji.");
    }
}

std::vector<Sensor> DataManager::getSensors(int stationId, bool forceRefresh) {
    if (!forceRefresh && m_db.sensorsExist(stationId)) {
        return m_db.loadSensors(stationId);
    }
    try {
        auto data = m_api.fetchSensors(stationId);
        m_db.saveSensors(stationId, data);
        m_offline = false;
        return data;
    } catch (const std::exception& e) {
        std::string msg = e.what();
        if (m_db.sensorsExist(stationId)) {
            m_offline = true;
            return m_db.loadSensors(stationId);
        }
        if (msg.find("Błąd połączenia") != std::string::npos ||
            msg.find("Błąd HTTP") != std::string::npos) {
            m_offline = true;
            }
        return {};
    }
}

SensorData DataManager::getMeasurements(int sensorId, bool forceRefresh) {
    if (!forceRefresh && m_db.sensorDataExists(sensorId)) {
        return m_db.loadSensorData(sensorId);
    }
    try {
        auto data = m_api.fetchMeasurements(sensorId);
        m_db.saveSensorData(sensorId, data);
        m_offline = false;
        return data;
    } catch (const std::exception& e) {
        std::string msg = e.what();
        if (m_db.sensorDataExists(sensorId)) {
            m_offline = true;
            return m_db.loadSensorData(sensorId);
        }
        if (msg.find("Błąd połączenia") != std::string::npos ||
            msg.find("Błąd HTTP") != std::string::npos) {
            m_offline = true;
            }
        return {};
    }
}
