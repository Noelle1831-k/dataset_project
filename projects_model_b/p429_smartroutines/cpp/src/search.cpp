#include "common.hpp"

using namespace std;

namespace engine {

vector<Exercise> srch_filter(const Registry &registry, const string &muscle,
                              i64 maxmin) {
    return registry.exercises_for(muscle, maxmin);
}

vector<LeaderRow> srch_leaderboard(const Registry &registry, i64 k) {
    map<string, LeaderRow> totals = registry.totals_by_user();
    vector<LeaderRow> rows;
    for (const auto &cell : totals) {
        rows.push_back(cell.second);
    }
    sort(rows.begin(), rows.end(), [](const LeaderRow &a, const LeaderRow &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        if (a.minutes != b.minutes) {
            return a.minutes > b.minutes;
        }
        return a.uid < b.uid;
    });
    if (k >= 0 && static_cast<i64>(rows.size()) > k) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

string srch_focus(const Registry &registry, const string &uid) {
    vector<Routine> routines = registry.user_routines(uid);
    map<string, i64> loads;
    for (const Routine &routine : routines) {
        for (const string &ex_id : routine.entries) {
            auto it = registry.exercises.find(ex_id);
            if (it == registry.exercises.end()) {
                continue;
            }
            const Exercise &ex = it->second;
            loads[ex.muscle] += static_cast<i64>(ex.minutes) * ex.intensity;
        }
    }
    if (loads.empty()) {
        return "none";
    }
    string focus;
    i64 best = -1;
    for (const auto &cell : loads) {
        if (cell.second > best ||
            (cell.second == best && (focus.empty() || cell.first < focus))) {
            best = cell.second;
            focus = cell.first;
        }
    }
    return focus;
}

}  // namespace engine
