#include "ApiClient.h"

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

const std::string ApiClient::BASE_URL = "https://api.gios.gov.pl/pjp-api/v1/rest";

ApiClient::ApiClient() {}

std::string ApiClient::get(const std::string& url) {
    cpr::Response r = cpr::Get(cpr::Url{url}, cpr::Timeout{10000}, cpr::VerifySsl{false});

    if (r.error) {
        throw std::runtime_error("Błąd połączenia: " + r.error.message);
    }
    if (r.status_code != 200) {
        throw std::runtime_error("Błąd HTTP: " + std::to_string(r.status_code));
    }
    if (r.text.empty()) {
        throw std::runtime_error("Pusta odpowiedź serwera");
    }
    return r.text;
}

std::vector<Station> ApiClient::fetchAllStations() {
    json root = json::parse(get(BASE_URL + "/station/findAll?size=500"));
    json arr  = root["Lista stacji pomiarowych"];
    if (!arr.is_array()) throw std::runtime_error("Nieoczekiwana struktura JSON stacji");

    std::vector<Station> result;
    for (const auto& item : arr) {
        Station s;
        s.id   = item.value("Identyfikator stacji", 0);
        s.name = item.contains("Nazwa stacji")  && !item["Nazwa stacji"].is_null()  ? item["Nazwa stacji"].get<std::string>()  : "";
        s.city = item.contains("Nazwa miasta")  && !item["Nazwa miasta"].is_null()  ? item["Nazwa miasta"].get<std::string>()  : "";
        s.address = item.contains("Ulica")      && !item["Ulica"].is_null()         ? item["Ulica"].get<std::string>()         : "";
        try {
            if (item.contains("WGS84 \xCF\x86 N") && !item["WGS84 \xCF\x86 N"].is_null())
                s.latitude  = std::stod(item["WGS84 \xCF\x86 N"].get<std::string>());
            if (item.contains("WGS84 \xCE\xBB E") && !item["WGS84 \xCE\xBB E"].is_null())
                s.longitude = std::stod(item["WGS84 \xCE\xBB E"].get<std::string>());
        } catch (...) {}
        result.push_back(s);
    }
    return result;
}

std::vector<Sensor> ApiClient::fetchSensors(int stationId) {
    json root = json::parse(get(BASE_URL + "/station/sensors/" + std::to_string(stationId)));
    json arr  = root["Lista stanowisk pomiarowych dla podanej stacji"];
    if (!arr.is_array()) throw std::runtime_error("Nieoczekiwana struktura JSON czujników");

    std::vector<Sensor> result;
    for (const auto& item : arr) {
        Sensor s;
        s.id           = item.value("Identyfikator stanowiska", 0);
        s.stationId    = stationId;
        s.paramName    = item.value("Wskaźnik", "");
        s.paramCode    = item.value("Kod stanowiska", "");
        s.paramFormula = item.value("Wskaźnik - wzór", "");
        result.push_back(s);
    }
    return result;
}

SensorData ApiClient::fetchMeasurements(int sensorId) {
    json root = json::parse(get(BASE_URL + "/data/getData/" + std::to_string(sensorId)));
    json arr  = root["Lista danych pomiarowych"];
    if (!arr.is_array()) return SensorData{};

    SensorData result;
    if (!arr.empty()) result.key = arr[0].value("Kod stanowiska", "");

    for (const auto& item : arr) {
        Measurement m;
        m.date = item.value("Data", "");
        if (item.contains("Wartość") && !item["Wartość"].is_null()) {
            auto& v = item["Wartość"];
            if (v.is_number()) {
                m.value = v.get<double>();
            } else if (v.is_string()) {
                try { m.value = std::stod(v.get<std::string>()); } catch (...) {}
            }
        }
        result.measurements.push_back(m);
    }
    return result;
}
