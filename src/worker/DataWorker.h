#pragma once

#include <QObject>
#include <QString>
#include "models/DataModels.h"
#include "logic/DataManager.h"

/**
 * @brief Wykonuje operacje sieciowe w osobnym wątku Qt.
 *
 * Obiekt tej klasy jest przenoszony do osobnego QThread metodą
 * moveToThread(). Wszystkie sloty wykonują się w wątku roboczym,
 * dzięki czemu GUI nie blokuje się podczas pobierania danych.
 * Wyniki przekazywane są do wątku GUI przez sygnały Qt
 * z automatycznym kolejkowaniem (Qt::QueuedConnection).
 */
class DataWorker : public QObject {
    Q_OBJECT
public:
    explicit DataWorker(QObject* parent = nullptr);

public slots:
    /**
     * @brief Slot: pobiera listę stacji w wątku roboczym.
     * @param forceRefresh Gdy true, pomija cache i pobiera z sieci.
     */
    void loadStations(bool forceRefresh);

    /**
     * @brief Slot: pobiera czujniki stacji w wątku roboczym.
     * @param stationId Identyfikator stacji.
     * @param forceRefresh Gdy true, pomija cache i pobiera z sieci.
     */
    void loadSensors(int stationId, bool forceRefresh);

    /**
     * @brief Slot: pobiera dane pomiarowe w wątku roboczym.
     * @param sensorId Identyfikator czujnika.
     * @param forceRefresh Gdy true, pomija cache i pobiera z sieci.
     */
    void loadMeasurements(int sensorId, bool forceRefresh);

signals:
    /// @brief Emitowany gdy lista stacji jest gotowa.
    void stationsReady(std::vector<Station> stations, bool offline);

    /// @brief Emitowany gdy lista czujników jest gotowa.
    void sensorsReady(std::vector<Sensor> sensors, bool offline);

    /// @brief Emitowany gdy dane pomiarowe są gotowe.
    void measurementsReady(SensorData data, bool offline);

    /// @brief Emitowany gdy wystąpi błąd niemożliwy do obsłużenia lokalnie.
    void errorOccurred(QString message);

private:
    DataManager m_manager; ///< Menedżer danych obsługujący cache i API.
};
