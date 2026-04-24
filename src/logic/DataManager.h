#pragma once

#include <vector>
#include "models/DataModels.h"
#include "api/ApiClient.h"
#include "database/LocalDatabase.h"

/**
 * @brief Koordynuje pobieranie danych z API i lokalnej bazy danych.
 *
 * Implementuje wzorzec cache-aside: dane pobierane są najpierw
 * z lokalnego cache, a sieć odpytywana jest tylko przy braku cache
 * lub wymuszonym odświeżeniu. W przypadku błędu sieci automatycznie
 * przełącza się na dane historyczne z lokalnej bazy.
 */
class DataManager {
public:
    DataManager();

    /**
     * @brief Zwraca listę stacji pomiarowych.
     * @param forceRefresh Gdy true, pomija cache i pobiera dane z sieci.
     * @return Wektor obiektów Station.
     * @throws std::runtime_error Gdy brak sieci i brak danych lokalnych.
     */
    std::vector<Station> getStations(bool forceRefresh = false);

    /**
     * @brief Zwraca listę czujników dla wskazanej stacji.
     * @param stationId Identyfikator stacji.
     * @param forceRefresh Gdy true, pomija cache i pobiera dane z sieci.
     * @return Wektor obiektów Sensor.
     */
    std::vector<Sensor> getSensors(int stationId, bool forceRefresh = false);

    /**
     * @brief Zwraca dane pomiarowe dla wskazanego czujnika.
     * @param sensorId Identyfikator czujnika.
     * @param forceRefresh Gdy true, pomija cache i pobiera dane z sieci.
     * @return Obiekt SensorData z listą pomiarów.
     */
    SensorData getMeasurements(int sensorId, bool forceRefresh = false);

    /**
     * @brief Informuje czy aplikacja działa w trybie offline.
     * @return true jeśli ostatnia operacja sieciowa zakończyła się błędem.
     */
    bool isOffline() const { return m_offline; }

private:
    ApiClient     m_api;      ///< Klient HTTP do komunikacji z API GIOŚ.
    LocalDatabase m_db;       ///< Lokalna baza danych JSON.
    bool          m_offline = false; ///< Flaga trybu offline.
};
