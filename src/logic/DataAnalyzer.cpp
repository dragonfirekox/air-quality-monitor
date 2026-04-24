#include "DataAnalyzer.h"
#include <algorithm>
#include <numeric>
#include <cmath>
#include <sstream>
#include <iomanip>

AnalysisResult DataAnalyzer::analyze(const std::vector<Measurement>& measurements) const {
    AnalysisResult result;

    std::vector<std::pair<double, std::string>> valid;
    for (const auto& m : measurements) {
        if (m.value.has_value()) valid.push_back({m.value.value(), m.date});
    }

    if (valid.empty()) {
        result.trend = "Brak danych";
        return result;
    }

    auto minIt = std::min_element(valid.begin(), valid.end(),
        [](const auto& a, const auto& b){ return a.first < b.first; });
    auto maxIt = std::max_element(valid.begin(), valid.end(),
        [](const auto& a, const auto& b){ return a.first < b.first; });

    result.minValue = minIt->first;
    result.minDate  = minIt->second;
    result.maxValue = maxIt->first;
    result.maxDate  = maxIt->second;

    double sum = 0.0;
    for (const auto& [v, _] : valid) sum += v;
    result.average = sum / static_cast<double>(valid.size());

    int n = static_cast<int>(valid.size());
    double sx = 0, sy = 0, sxy = 0, sx2 = 0;
    for (int i = 0; i < n; ++i) {
        sx  += i; // suma indeksow
        sy  += valid[i].first; // suma wartosci y
        sxy += i * valid[i].first; // suma czas * wartosc
        sx2 += i * i; // suma kwadratow x
    }
    double denom = n * sx2 - sx * sx;
    if (std::abs(denom) < 1e-9) {
        result.trend = "Stabilny →";
    } else {
        double slope = (n * sxy - sx * sy) / denom;
        double threshold = std::abs(result.average.value()) * 0.01; //1% sredniej z wszystkich pomiearow
        if (slope > threshold)       result.trend = "Rosnący ↑";
        else if (slope < -threshold) result.trend = "Malejący ↓";
        else                         result.trend = "Stabilny →";
    }

    return result;
}

std::vector<Measurement> DataAnalyzer::filterByDays(
    const std::vector<Measurement>& measurements, int days) const
{
    if (measurements.empty() || days <= 0) return measurements;

    std::string newest;
    for (const auto& m : measurements) {
        if (m.date > newest) newest = m.date;
    }
    if (newest.size() < 10) return measurements;

    int y = std::stoi(newest.substr(0, 4));
    int mo = std::stoi(newest.substr(5, 2));
    int d  = std::stoi(newest.substr(8, 2));

    d -= days;
    while (d <= 0) {
        mo--;
        if (mo <= 0) { mo = 12; y--; }
        int dim[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        bool leap = (y%4==0 && y%100!=0) || y%400==0;
        d += (mo == 2 && leap) ? 29 : dim[mo-1];
    }

    std::ostringstream oss;
    oss << y << "-" << std::setw(2) << std::setfill('0') << mo
        << "-" << std::setw(2) << std::setfill('0') << d;
    std::string cutoff = oss.str();

    std::vector<Measurement> result;
    for (const auto& m : measurements) {
        if (m.date >= cutoff) result.push_back(m);
    }
    return result;
}
