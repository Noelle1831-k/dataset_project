#include "app.hpp"

static const int kScoreCap = 10000;

int bonusOf(int goals, int shots) {
    if (shots <= 0) {
        return 0;
    }
    return (goals * 1000) / shots;
}

int penaltyOf(int minutes) {
    if (minutes > 90) {
        int extra = minutes - 90;
        int scaled = extra * 5;
        return scaled > 250 ? 250 : scaled;
    }
    if (minutes < 30) {
        int shortfall = 30 - minutes;
        int scaled = shortfall * 5;
        return scaled > 150 ? 150 : scaled;
    }
    return 0;
}

int scoreOf(int goals, int assists, int minutes, int shots) {
    int raw = goals * 420 + assists * 180 + shots * 45;
    raw += bonusOf(goals, shots);
    raw -= penaltyOf(minutes);
    if (raw < 0) {
        return 0;
    }
    if (raw > kScoreCap) {
        return kScoreCap;
    }
    return raw;
}

std::string tierOf(int score) {
    if (score >= 6500) {
        return "ELITE";
    }
    if (score >= 4500) {
        return "STRONG";
    }
    if (score >= 3000) {
        return "SOLID";
    }
    if (score >= 1500) {
        return "AVERAGE";
    }
    return "POOR";
}

int meanOf(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t idx = 0; idx < values.size(); ++idx) {
        total += values[idx];
    }
    return static_cast<int>(total / static_cast<long long>(values.size()));
}

int medianOf(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t size = values.size();
    std::size_t mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    long long pair = static_cast<long long>(values[mid - 1]) + static_cast<long long>(values[mid]);
    return static_cast<int>(pair / 2);
}

Stats statsOf(const std::vector<PerformanceRecord> &records) {
    Stats agg;
    std::vector<int> values;
    for (std::size_t idx = 0; idx < records.size(); ++idx) {
        int score = scoreOf(records[idx].goals, records[idx].assists, records[idx].minutes, records[idx].shots);
        values.push_back(score);
        agg.goals += records[idx].goals;
        if (tierOf(score) == "ELITE") {
            agg.elite += 1;
        }
    }
    long long total = 0;
    for (std::size_t idx = 0; idx < values.size(); ++idx) {
        total += values[idx];
    }
    agg.records = static_cast<int>(values.size());
    agg.total = total;
    agg.mean = meanOf(values);
    agg.median = medianOf(values);
    if (!values.empty()) {
        int peak = values[0];
        int low = values[0];
        for (std::size_t idx = 1; idx < values.size(); ++idx) {
            if (values[idx] > peak) {
                peak = values[idx];
            }
            if (values[idx] < low) {
                low = values[idx];
            }
        }
        agg.maxValue = peak;
        agg.minValue = low;
    }
    return agg;
}

std::string formatStats(int athletes, const Stats &agg) {
    std::string line = "STATS";
    line += " athletes=" + std::to_string(athletes);
    line += " records=" + std::to_string(agg.records);
    line += " total=" + std::to_string(agg.total);
    line += " mean=" + std::to_string(agg.mean);
    line += " median=" + std::to_string(agg.median);
    line += " max=" + std::to_string(agg.maxValue);
    line += " min=" + std::to_string(agg.minValue);
    line += " elite=" + std::to_string(agg.elite);
    return line;
}
