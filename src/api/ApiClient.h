#pragma once

#include <string>
#include <vector>
#include "models/DataModels.h"

/**
 * @brief Klient HTTP do komunikacji z REST API GIOŚ.
 *
 * Pobiera dane z publicznie dostępnego API Głównego Inspektoratu
 * Ochrony Środowiska. Wszystkie metody publiczne rzucają
 * std::runtime_error w przypadku błędu sieci lub nieoczekiwanej
 * struktury odpowiedzi JSON.
 */
class ApiClient {
public:
    ApiClient();

    /**
     * @brief Pobiera listę wszystkich stacji pomiarowych w Polsce.
     * @return Wektor obiektów Station.
     * @throws std::runtime_error Gdy żądanie HTTP nie powiedzie się.
     */
    std::vector<Station> fetchAllStations();

    /**
     * @brief Pobiera listę czujników dla wskazanej stacji.
     * @param stationId Identyfikator stacji pomiarowej.
     * @return Wektor obiektów Sensor.
     * @throws std::runtime_error Gdy żądanie HTTP nie powiedzie się.
     */
    std::vector<Sensor> fetchSensors(int stationId);

    /**
     * @brief Pobiera dane pomiarowe dla wskazanego czujnika.
     * @param sensorId Identyfikator stanowiska pomiarowego.
     * @return Obiekt SensorData z listą pomiarów.
     * @throws std::runtime_error Gdy żądanie HTTP nie powiedzie się.
     */
    SensorData fetchMeasurements(int sensorId);

private:
    static const std::string BASE_URL; ///< Bazowy adres URL API GIOŚ v1.

    /**
     * @brief Wykonuje żądanie HTTP GET i zwraca treść odpowiedzi.
     * @param url Pełny adres URL żądania.
     * @return Treść odpowiedzi jako string.
     * @throws std::runtime_error Gdy wystąpi błąd sieci lub kod HTTP != 200.
     */
    std::string get(const std::string& url);
};
