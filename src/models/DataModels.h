#pragma once

#include <string>
#include <vector>
#include <optional>
#include <QMetaType>

/**
 * @brief Reprezentuje stację pomiarową GIOŚ.
 */
struct Station {
    int id = 0;                ///< Unikalny identyfikator stacji.
    std::string name;          ///< Nazwa stacji pomiarowej.
    std::string city;          ///< Miejscowość, w której znajduje się stacja.
    std::string address;       ///< Adres uliczny stacji.
    double latitude  = 0.0;   ///< Szerokość geograficzna (WGS84).
    double longitude = 0.0;   ///< Długość geograficzna (WGS84).
};

/**
 * @brief Reprezentuje stanowisko pomiarowe (czujnik) w stacji.
 */
struct Sensor {
    int id        = 0;         ///< Unikalny identyfikator stanowiska.
    int stationId = 0;         ///< Identyfikator stacji nadrzędnej.
    std::string paramName;     ///< Pełna nazwa mierzonego parametru.
    std::string paramCode;     ///< Kod stanowiska pomiarowego.
    std::string paramFormula;  ///< Symbol chemiczny lub skrót parametru.
};

/**
 * @brief Pojedynczy pomiar — para data/wartość.
 */
struct Measurement {
    std::string date;              ///< Data i czas pomiaru w formacie "YYYY-MM-DD HH:mm:ss".
    std::optional<double> value;   ///< Zmierzona wartość; brak wartości gdy pomiar nie został wykonany.
};

/**
 * @brief Zbiór danych pomiarowych dla jednego stanowiska.
 */
struct SensorData {
    std::string key;                        ///< Kod stanowiska pomiarowego.
    std::vector<Measurement> measurements;  ///< Lista pomiarów posortowanych malejąco po dacie.
};

/**
 * @brief Wynik analizy statystycznej serii pomiarów.
 */
struct AnalysisResult {
    std::optional<double> minValue; ///< Minimalna zmierzona wartość.
    std::string minDate;            ///< Data i czas wystąpienia minimum.
    std::optional<double> maxValue; ///< Maksymalna zmierzona wartość.
    std::string maxDate;            ///< Data i czas wystąpienia maksimum.
    std::optional<double> average;  ///< Średnia arytmetyczna wszystkich ważnych pomiarów.
    std::string trend;              ///< Słowny opis trendu: "Rosnący ↑", "Malejący ↓" lub "Stabilny →".
};

Q_DECLARE_METATYPE(Station)
Q_DECLARE_METATYPE(Sensor)
Q_DECLARE_METATYPE(SensorData)
