#include "common.hpp"
#include <algorithm>

namespace engine {
using namespace std;

string met_band_for_total(i64 total) {
    if (total < 100) return "ROOKIE";
    if (total < 300) return "STEADY";
    if (total < 600) return "STRONG";
    return "ELITE";
}

Summary met_evaluate(const Athlete &athlete, const vector<Plan> &plans) {
    vector<i64> scores;
    for (const Plan &plan : plans) {
        if (plan.athleteId == athlete.id && plan.status == "COMPLETED") {
            scores.push_back(plan.score);
        }
    }
    sort(scores.begin(), scores.end());
    Summary summary;
    summary.sessions = static_cast<i64>(scores.size());
    for (i64 score : scores) {
        summary.total += score;
    }
    summary.average = summary.sessions == 0 ? 0 : summary.total / summary.sessions;
    summary.best = scores.empty() ? 0 : scores.back();
    if (!scores.empty()) {
        size_t middle = scores.size() / 2;
        if (scores.size() % 2 == 1) {
            summary.median = scores[middle];
        } else {
            summary.median = (scores[middle - 1] + scores[middle]) / 2;
        }
    }
    summary.band = met_band_for_total(summary.total);
    return summary;
}

string met_report(const Athlete &athlete, const vector<Plan> &plans) {
    Summary stats = met_evaluate(athlete, plans);
    char buffer[320];
    snprintf(buffer, sizeof(buffer),
             "OK REPORT athlete=%s sport=%s sessions=%lld total=%lld avg=%lld "
             "best=%lld median=%lld fatigue=%d band=%s",
             athlete.id.c_str(), athlete.sport.c_str(),
             static_cast<long long>(stats.sessions),
             static_cast<long long>(stats.total),
             static_cast<long long>(stats.average),
             static_cast<long long>(stats.best),
             static_cast<long long>(stats.median), athlete.fatigue,
             stats.band.c_str());
    return string(buffer);
}

vector<string> met_leaderboard(const vector<Athlete> &rows) {
    vector<string> lines;
    char header[80];
    snprintf(header, sizeof(header), "OK LEADERBOARD count=%zu", rows.size());
    lines.push_back(header);
    for (size_t index = 0; index < rows.size(); ++index) {
        const Athlete &athlete = rows[index];
        char buffer[160];
        snprintf(buffer, sizeof(buffer),
                 "#%zu athlete=%s sport=%s total=%lld sessions=%d",
                 index + 1, athlete.id.c_str(), athlete.sport.c_str(),
                 static_cast<long long>(athlete.total), athlete.completed);
        lines.push_back(buffer);
    }
    return lines;
}
}
