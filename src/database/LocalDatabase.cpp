#include "LocalDatabase.h"

#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <stdexcept>

using json = nlohmann::json;
namespace fs = std::filesystem;

LocalDatabase::LocalDatabase(const std::string& dir) : m_dir(dir) {
    fs::create_directories(m_dir);
}

std::string LocalDatabase::path(const std::string& filename) const {
    return m_dir + "/" + filename;
}

bool LocalDatabase::stationsExist() const {
    return fs::exists(path("stations.json"));
}

bool LocalDatabase::sensorsExist(int stationId) const {
    return fs::exists(path("sensors_" + std::to_string(stationId) + ".json"));
}

bool LocalDatabase::sensorDataExists(int sensorId) const {
    return fs::exists(path("data_" + std::to_string(sensorId) + ".json"));
}

void LocalDatabase::saveStations(const std::vector<Station>& v) {
    json arr = json::array();
    for (const auto& s : v) {
        arr.push_back({{"id", s.id}, {"name", s.name}, {"city", s.city},
                       {"address", s.address}, {"lat", s.latitude}, {"lon", s.longitude}});
    }
    std::ofstream f(path("stations.json"));
    if (!f) throw std::runtime_error("Nie można zapisać stacji");
    f << arr.dump(2);
}

std::vector<Station> LocalDatabase::loadStations() {
    std::ifstream f(path("stations.json"));
    if (!f) throw std::runtime_error("Brak lokalnego pliku stacji");
    json arr = json::parse(f);
    std::vector<Station> result;
    for (const auto& item : arr) {
        Station s;
        s.id        = item.value("id", 0);
        s.name      = item.value("name", "");
        s.city      = item.value("city", "");
        s.address   = item.value("address", "");
        s.latitude  = item.value("lat", 0.0);
        s.longitude = item.value("lon", 0.0);
        result.push_back(s);
    }
    return result;
}

void LocalDatabase::saveSensors(int stationId, const std::vector<Sensor>& v) {
    json arr = json::array();
    for (const auto& s : v) {
        arr.push_back({{"id", s.id}, {"stationId", s.stationId},
                       {"paramName", s.paramName}, {"paramCode", s.paramCode},
                       {"paramFormula", s.paramFormula}});
    }
    std::ofstream f(path("sensors_" + std::to_string(stationId) + ".json"));
    if (!f) throw std::runtime_error("Nie można zapisać czujników");
    f << arr.dump(2);
}

std::vector<Sensor> LocalDatabase::loadSensors(int stationId) {
    std::ifstream f(path("sensors_" + std::to_string(stationId) + ".json"));
    if (!f) throw std::runtime_error("Brak lokalnego pliku czujników");
    json arr = json::parse(f);
    std::vector<Sensor> result;
    for (const auto& item : arr) {
        Sensor s;
        s.id           = item.value("id", 0);
        s.stationId    = item.value("stationId", stationId);
        s.paramName    = item.value("paramName", "");
        s.paramCode    = item.value("paramCode", "");
        s.paramFormula = item.value("paramFormula", "");
        result.push_back(s);
    }
    return result;
}

void LocalDatabase::saveSensorData(int sensorId, const SensorData& d) {
    json obj;
    obj["key"] = d.key;
    obj["values"] = json::array();
    for (const auto& m : d.measurements) {
        json entry;
        entry["date"]  = m.date;
        entry["value"] = m.value.has_value() ? json(m.value.value()) : json(nullptr);
        obj["values"].push_back(entry);
    }
    std::ofstream f(path("data_" + std::to_string(sensorId) + ".json"));
    if (!f) throw std::runtime_error("Nie można zapisać danych pomiarowych");
    f << obj.dump(2);
}

SensorData LocalDatabase::loadSensorData(int sensorId) {
    std::ifstream f(path("data_" + std::to_string(sensorId) + ".json"));
    if (!f) throw std::runtime_error("Brak lokalnych danych pomiarowych");
    json obj = json::parse(f);
    SensorData result;
    result.key = obj.value("key", "");
    for (const auto& item : obj.value("values", json::array())) {
        Measurement m;
        m.date = item.value("date", "");
        if (item.contains("value") && !item["value"].is_null())
            m.value = item["value"].get<double>();
        result.measurements.push_back(m);
    }
    return result;
}
