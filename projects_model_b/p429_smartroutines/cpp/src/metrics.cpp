#include "common.hpp"

using namespace std;

namespace engine {

i64 met_average(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 met_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 met_score(int minutes, int effort, int planned) {
    if (planned <= 0) {
        return 0;
    }
    i64 raw = static_cast<i64>(minutes) * effort * 100 / planned;
    return raw < 1000 ? raw : 1000;
}

string met_report(const Registry &registry, const string &uid) {
    const Profile &profile = registry.get_profile(uid);
    vector<LogEntry> logs = registry.user_logs(uid);
    vector<i64> scores;
    i64 minutes = 0;
    for (const LogEntry &entry : logs) {
        scores.push_back(entry.score);
        minutes += entry.minutes;
    }
    i64 denom = static_cast<i64>(profile.minutes) * std::max<size_t>(1, logs.size());
    i64 adherence = (minutes * 100) / denom;
    if (adherence > 100) {
        adherence = 100;
    }
    i64 best = 0;
    for (i64 score : scores) {
        best = std::max(best, score);
    }
    ostringstream out;
    out << "OK REPORT uid=" << uid
        << " logs=" << logs.size()
        << " minutes=" << minutes
        << " avg=" << met_average(scores)
        << " median=" << met_median(scores)
        << " best=" << best
        << " adherence=" << adherence
        << " focus=" << srch_focus(registry, uid);
    return out.str();
}

vector<string> met_render_filter(const vector<Exercise> &rows) {
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(rows.size()));
    for (const Exercise &ex : rows) {
        lines.push_back("EX " + ex.id + " " + ex.name + " " + ex.muscle + " " +
                        to_string(ex.minutes) + " " + to_string(ex.intensity) + " " +
                        ex.equip);
    }
    return lines;
}

vector<string> met_render_leaderboard(const vector<LeaderRow> &rows) {
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(rows.size()));
    int rank = 1;
    for (const LeaderRow &row : rows) {
        lines.push_back("LB " + to_string(rank) + " " + row.uid + " score=" +
                        to_string(row.score) + " minutes=" + to_string(row.minutes) +
                        " logs=" + to_string(row.logs));
        ++rank;
    }
    return lines;
}

}  // namespace engine
