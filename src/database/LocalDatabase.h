#pragma once

#include <string>
#include <vector>
#include "models/DataModels.h"

/**
 * @brief Lokalna baza danych przechowująca dane w plikach JSON.
 *
 * Każdy typ danych zapisywany jest w osobnym pliku w katalogu
 * przekazanym do konstruktora. Katalog tworzony jest automatycznie
 * przy pierwszym uruchomieniu.
 */
class LocalDatabase {
public:
    /**
     * @brief Konstruktor tworzący katalog bazy danych jeśli nie istnieje.
     * @param dir Ścieżka do katalogu przechowującego pliki JSON.
     */
    explicit LocalDatabase(const std::string& dir);

    /**
     * @brief Zapisuje listę stacji do pliku stations.json.
     * @param v Wektor stacji do zapisania.
     */
    void saveStations(const std::vector<Station>& v);

    /**
     * @brief Wczytuje listę stacji z pliku stations.json.
     * @return Wektor wczytanych stacji.
     * @throws std::runtime_error Gdy plik nie istnieje lub jest uszkodzony.
     */
    std::vector<Station> loadStations();

    /// @brief Sprawdza czy plik stacji istnieje na dysku.
    bool stationsExist() const;

    /**
     * @brief Zapisuje czujniki stacji do pliku sensors_{id}.json.
     * @param stationId Identyfikator stacji.
     * @param v Wektor czujników do zapisania.
     */
    void saveSensors(int stationId, const std::vector<Sensor>& v);

    /**
     * @brief Wczytuje czujniki stacji z pliku sensors_{id}.json.
     * @param stationId Identyfikator stacji.
     * @return Wektor wczytanych czujników.
     */
    std::vector<Sensor> loadSensors(int stationId);

    /// @brief Sprawdza czy plik czujników dla danej stacji istnieje.
    bool sensorsExist(int stationId) const;

    /**
     * @brief Zapisuje dane pomiarowe do pliku data_{id}.json.
     * @param sensorId Identyfikator czujnika.
     * @param d Dane pomiarowe do zapisania.
     */
    void saveSensorData(int sensorId, const SensorData& d);

    /**
     * @brief Wczytuje dane pomiarowe z pliku data_{id}.json.
     * @param sensorId Identyfikator czujnika.
     * @return Obiekt SensorData z listą pomiarów.
     */
    SensorData loadSensorData(int sensorId);

    /// @brief Sprawdza czy plik danych pomiarowych dla danego czujnika istnieje.
    bool sensorDataExists(int sensorId) const;

private:
    std::string m_dir; ///< Ścieżka do katalogu z plikami JSON.

    /// @brief Zwraca pełną ścieżkę do pliku w katalogu bazy danych.
    std::string path(const std::string& filename) const;
};
