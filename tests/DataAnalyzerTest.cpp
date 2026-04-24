#include <gtest/gtest.h>
#include "../src/logic/DataAnalyzer.h"

static Measurement makeMeasurement(const std::string& date, std::optional<double> value) {
    Measurement m;
    m.date  = date;
    m.value = value;
    return m;
}

class DataAnalyzerTest : public ::testing::Test {
protected:
    DataAnalyzer analyzer;
};

TEST_F(DataAnalyzerTest, AnalyzeEmptyReturnsNullValues) { // pusta lista
    std::vector<Measurement> empty;
    AnalysisResult result = analyzer.analyze(empty);

    EXPECT_FALSE(result.minValue.has_value());
    EXPECT_FALSE(result.maxValue.has_value());
    EXPECT_FALSE(result.average.has_value());
    EXPECT_EQ(result.trend, "Brak danych");
}

TEST_F(DataAnalyzerTest, AnalyzeAllNullsReturnsNullValues) { //daty + pusta lista
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-01 10:00:00", std::nullopt),
        makeMeasurement("2026-04-01 11:00:00", std::nullopt),
        makeMeasurement("2026-04-01 12:00:00", std::nullopt)
    };
    AnalysisResult result = analyzer.analyze(ms);

    EXPECT_FALSE(result.minValue.has_value());
    EXPECT_FALSE(result.maxValue.has_value());
    EXPECT_FALSE(result.average.has_value());
    EXPECT_EQ(result.trend, "Brak danych");
}

TEST_F(DataAnalyzerTest, AnalyzeCorrectMinMax) {
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-01 10:00:00", 15.0),
        makeMeasurement("2026-04-01 11:00:00", 5.0),
        makeMeasurement("2026-04-01 12:00:00", 25.0),
        makeMeasurement("2026-04-01 13:00:00", 10.0)
    };
    AnalysisResult result = analyzer.analyze(ms);

    ASSERT_TRUE(result.minValue.has_value());
    ASSERT_TRUE(result.maxValue.has_value());
    EXPECT_DOUBLE_EQ(result.minValue.value(), 5.0);
    EXPECT_DOUBLE_EQ(result.maxValue.value(), 25.0);
    EXPECT_EQ(result.minDate, "2026-04-01 11:00:00");
    EXPECT_EQ(result.maxDate, "2026-04-01 12:00:00");
}

TEST_F(DataAnalyzerTest, AnalyzeCorrectAverage) {
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-01 10:00:00", 10.0),
        makeMeasurement("2026-04-01 11:00:00", 20.0),
        makeMeasurement("2026-04-01 12:00:00", 30.0)
    };
    AnalysisResult result = analyzer.analyze(ms);

    ASSERT_TRUE(result.average.has_value());
    EXPECT_DOUBLE_EQ(result.average.value(), 20.0);
}

TEST_F(DataAnalyzerTest, AnalyzeNullsSkippedInAverage) { // 2 pomiary + 1 pusty
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-01 10:00:00", 10.0),
        makeMeasurement("2026-04-01 11:00:00", std::nullopt),
        makeMeasurement("2026-04-01 12:00:00", 30.0)
    };
    AnalysisResult result = analyzer.analyze(ms);

    ASSERT_TRUE(result.average.has_value());
    EXPECT_DOUBLE_EQ(result.average.value(), 20.0);
}

TEST_F(DataAnalyzerTest, AnalyzeTrendRising) {
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-01 10:00:00", 5.0),
        makeMeasurement("2026-04-01 11:00:00", 15.0),
        makeMeasurement("2026-04-01 12:00:00", 25.0),
        makeMeasurement("2026-04-01 13:00:00", 35.0)
    };
    AnalysisResult result = analyzer.analyze(ms);

    EXPECT_EQ(result.trend, "Rosnący ↑");
}

TEST_F(DataAnalyzerTest, AnalyzeTrendFalling) {
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-01 10:00:00", 40.0),
        makeMeasurement("2026-04-01 11:00:00", 30.0),
        makeMeasurement("2026-04-01 12:00:00", 20.0),
        makeMeasurement("2026-04-01 13:00:00", 10.0)
    };
    AnalysisResult result = analyzer.analyze(ms);

    EXPECT_EQ(result.trend, "Malejący ↓");
}

TEST_F(DataAnalyzerTest, FilterByDaysZeroReturnsAll) { // filtrowanie starych pomiarw
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-15 10:00:00", 10.0),
        makeMeasurement("2026-04-10 10:00:00", 20.0),
        makeMeasurement("2026-04-01 10:00:00", 30.0)
    };
    auto result = analyzer.filterByDays(ms, 0);

    EXPECT_EQ(result.size(), ms.size());
}

TEST_F(DataAnalyzerTest, FilterByDaysRemovesOldMeasurements) { // odcinanie pomiarow po 7 dniach
    std::vector<Measurement> ms = {
        makeMeasurement("2026-04-22 10:00:00", 10.0),
        makeMeasurement("2026-04-20 10:00:00", 20.0),
        makeMeasurement("2026-04-10 10:00:00", 30.0),
        makeMeasurement("2026-04-01 10:00:00", 40.0)
    };
    auto result = analyzer.filterByDays(ms, 7);

    for (const auto& m : result) {
        EXPECT_GE(m.date, std::string("2026-04-15"));
    }
}

TEST_F(DataAnalyzerTest, FilterByDaysEmptyInputReturnsEmpty) { //odcinanie pomiarow po 7 dniach + pusta lista
    std::vector<Measurement> empty;
    auto result = analyzer.filterByDays(empty, 7);

    EXPECT_TRUE(result.empty());
}
