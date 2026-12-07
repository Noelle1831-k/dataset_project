#include "common.hpp"

namespace engine {
using namespace std;

i64 techniqueScore(const Athlete &athlete) {
    if (athlete.samples.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const Sample &sample : athlete.samples) {
        total += sample.accuracy;
    }
    return total / static_cast<i64>(athlete.samples.size());
}

vector<i64> angleValues(const Athlete &athlete) {
    vector<i64> values;
    values.reserve(athlete.samples.size());
    for (const Sample &sample : athlete.samples) {
        values.push_back(sample.angle);
    }
    std::sort(values.begin(), values.end());
    return values;
}

i64 meanAngle(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 medianAngle(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t count = values.size();
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

i64 percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    i64 index = (static_cast<i64>(values.size()) - 1) * percent / 100;
    return values[static_cast<size_t>(index)];
}

i64 spreadOf(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    return values.back() - values.front();
}

Stats evaluateMetrics(const Athlete &athlete) {
    vector<i64> values = angleValues(athlete);
    Stats stats;
    stats.samples = static_cast<i64>(athlete.samples.size());
    stats.score = techniqueScore(athlete);
    stats.grade = gradeFor(stats.score);
    stats.flags = flagsText(flagsFor(athlete));
    stats.mean = meanAngle(values);
    stats.median = medianAngle(values);
    stats.p90 = percentile(values, 90);
    stats.minValue = values.empty() ? 0 : values.front();
    stats.maxValue = values.empty() ? 0 : values.back();
    stats.spread = spreadOf(values);
    return stats;
}

string renderEval(const string &aid, const Stats &stats) {
    string line = "OK EVAL id=" + aid;
    line += " samples=" + to_string(stats.samples);
    line += " score=" + to_string(stats.score);
    line += " grade=" + stats.grade;
    line += " flags=" + stats.flags;
    return line;
}

string renderReport(const string &aid, const Stats &stats) {
    string line = "OK REPORT id=" + aid;
    line += " samples=" + to_string(stats.samples);
    line += " mean=" + to_string(stats.mean);
    line += " median=" + to_string(stats.median);
    line += " p90=" + to_string(stats.p90);
    line += " min=" + to_string(stats.minValue);
    line += " max=" + to_string(stats.maxValue);
    line += " spread=" + to_string(stats.spread);
    line += " score=" + to_string(stats.score);
    line += " grade=" + stats.grade;
    line += " flags=" + stats.flags;
    return line;
}

string renderRow(const string &aid, const Stats &stats) {
    return "ROW id=" + aid + " score=" + to_string(stats.score) + " grade=" + stats.grade;
}

string renderRank(i64 position, const string &aid, i64 score) {
    return "RANK " + to_string(position) + " id=" + aid + " score=" + to_string(score);
}

}  // namespace engine
