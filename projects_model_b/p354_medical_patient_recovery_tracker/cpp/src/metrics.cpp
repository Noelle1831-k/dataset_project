#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_mean(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t index = 0; index < values.size(); ++index) {
        total += values[index];
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::met_median(std::vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string engine::met_band(i64 score) {
    if (score >= 800) {
        return "strong";
    }
    if (score >= 500) {
        return "steady";
    }
    if (score >= 250) {
        return "guarded";
    }
    return "critical";
}

std::string engine::met_report(const Patient &patient) {
    i64 score = patient.score();
    return "REPORT id=" + patient.pid + " status=" + patient.status
        + " plan=" + patient.plan
        + " score=" + to_string(score)
        + " adherence_bps=" + to_string(patient.adherence_bps())
        + " milestones=" + to_string(patient.milestones.size())
        + " last_kind=" + patient.last_kind()
        + " trend=" + patient.trend()
        + " band=" + met_band(score);
}

std::string engine::met_row(const Patient &patient) {
    return "ROW id=" + patient.pid + " status=" + patient.status
        + " plan=" + patient.plan
        + " score=" + to_string(patient.score())
        + " adherence_bps=" + to_string(patient.adherence_bps())
        + " milestones=" + to_string(patient.milestones.size());
}

std::vector<std::string> engine::met_filter_block(const std::vector<Patient *> &patients) {
    vector<i64> scores;
    for (size_t index = 0; index < patients.size(); ++index) {
        scores.push_back(patients[index]->score());
    }
    i64 top = 0;
    for (size_t index = 0; index < scores.size(); ++index) {
        if (index == 0 || scores[index] > top) {
            top = scores[index];
        }
    }
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(patients.size())
        + " mean=" + to_string(met_mean(scores))
        + " median=" + to_string(met_median(scores))
        + " max=" + to_string(top));
    for (size_t index = 0; index < patients.size(); ++index) {
        lines.push_back(met_row(*patients[index]));
    }
    return lines;
}

std::vector<std::string> engine::met_leaderboard_block(
    const std::vector<std::pair<i64, Patient *>> &ranked) {
    vector<i64> scores;
    for (size_t index = 0; index < ranked.size(); ++index) {
        scores.push_back(ranked[index].second->score());
    }
    vector<string> lines;
    lines.push_back("LEADERBOARD count=" + to_string(ranked.size())
        + " mean=" + to_string(met_mean(scores)));
    for (size_t index = 0; index < ranked.size(); ++index) {
        i64 position = ranked[index].first;
        Patient &patient = *ranked[index].second;
        lines.push_back("RANK " + to_string(position) + " " + patient.pid + " "
            + to_string(patient.score()) + " " + met_band(patient.score()));
    }
    return lines;
}
