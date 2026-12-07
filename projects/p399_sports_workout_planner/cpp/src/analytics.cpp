#include "app.hpp"

using namespace std;

Summary summarize(const State &state) {
    Summary summary;
    long long scoreTotal = 0;
    for (int index = 0; index < state.count; index += 1) {
        const Exercise &record = state.exercises[index];
        summary.planned += record.duration;
        summary.sessions += record.sessions;
        summary.reps += record.totalReps;
        scoreTotal += recordScore(record);
        if (record.sessions > 0) {
            summary.done += 1;
        }
    }
    summary.total = state.count;
    summary.avg = summary.total == 0 ? 0 :
        static_cast<int>(scoreTotal / summary.total);
    summary.target = state.target;
    if (state.target > 0) {
        long long scaled = summary.planned * 10000LL / state.target;
        if (scaled > 10000LL) {
            scaled = 10000LL;
        }
        summary.progress = static_cast<int>(scaled);
    }
    const Exercise *best = bestRecord(state);
    summary.top = best == nullptr ? "-" : best->id;
    return summary;
}

string formatStats(const State &state) {
    Summary summary = summarize(state);
    return "STATS total=" + to_string(summary.total) +
           " planned=" + to_string(summary.planned) +
           " done=" + to_string(summary.done) +
           " sessions=" + to_string(summary.sessions) +
           " reps=" + to_string(summary.reps) +
           " avg=" + to_string(summary.avg) +
           " target=" + to_string(summary.target) +
           " progress=" + to_string(summary.progress) +
           " top=" + summary.top;
}

int recoveryDays(const State &state) {
    int days = state.target >= 300 ? 2 : 1;
    if (state.sport == "SWIM" || state.sport == "HIIT") {
        days += 1;
    }
    if (days > 3) {
        days = 3;
    }
    return days;
}

vector<string> formatTips(const State &state) {
    int caps[4] = {5, 8, 6, 3};
    int cap = caps[0];
    if (state.goal == "BULK") {
        cap = caps[1];
    } else if (state.goal == "ENDURANCE") {
        cap = caps[2];
    } else if (state.goal == "RECOVERY") {
        cap = caps[3];
    }
    int days = recoveryDays(state);
    vector<string> lines;
    lines.push_back("TIP warmup 10min mobility before " + state.sport);
    lines.push_back("TIP load cap " + to_string(cap) + "% weekly increase");
    lines.push_back("TIP recovery " + to_string(days) + " days per week");
    return lines;
}
