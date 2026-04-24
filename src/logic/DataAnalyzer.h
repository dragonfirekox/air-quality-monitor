#pragma once

#include <vector>
#include "models/DataModels.h"

/**
 * @brief Wykonuje analizę statystyczną danych pomiarowych.
 *
 * Klasa jest bezstanowa — wszystkie metody są oznaczone jako const
 * i nie modyfikują żadnego stanu. Można jej używać bez tworzenia
 * instancji obiektu jako zbioru funkcji pomocniczych.
 */
class DataAnalyzer {
public:
    /**
     * @brief Analizuje serię pomiarów i zwraca statystyki.
     *
     * Oblicza minimum, maksimum, średnią arytmetyczną oraz trend
     * metodą regresji liniowej (metoda najmniejszych kwadratów).
     * Pomiary z wartością null są pomijane w obliczeniach.
     *
     * @param measurements Wektor pomiarów do analizy.
     * @return Obiekt AnalysisResult ze statystykami.
     *         Jeśli brak ważnych pomiarów, pola opcjonalne są puste,
     *         a trend ma wartość "Brak danych".
     */
    AnalysisResult analyze(const std::vector<Measurement>& measurements) const;

    /**
     * @brief Filtruje pomiary do podanego przedziału czasowego.
     *
     * Wyznacza datę odcięcia jako (data najnowszego pomiaru - days dni)
     * i zwraca tylko pomiary nowsze od tej daty.
     *
     * @param measurements Wejściowy wektor pomiarów.
     * @param days Liczba dni wstecz od najnowszego pomiaru.
     *             Wartość 0 lub ujemna zwraca wszystkie pomiary bez filtrowania.
     * @return Przefiltrowany wektor pomiarów.
     */
    std::vector<Measurement> filterByDays(const std::vector<Measurement>& measurements, int days) const;
};
