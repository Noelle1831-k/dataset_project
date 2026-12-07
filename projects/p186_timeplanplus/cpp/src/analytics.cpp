#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

int medianInt(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    const std::size_t size = values.size();
    const std::size_t mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

std::string formatStats(const AppState &state) {
    Totals agg = totals(state);
    int pct = 0;
    if (agg.totalDur > 0) {
        pct = agg.totalDone * 100 / agg.totalDur;
    }
    int avg = 0;
    if (agg.count > 0) {
        avg = agg.totalDone / agg.count;
    }
    const int median = medianInt(agg.durations);
    return "STATS " + std::to_string(agg.count) + " " + std::to_string(agg.done)
        + " " + std::to_string(agg.open) + " " + std::to_string(agg.totalDur)
        + " " + std::to_string(agg.totalDone) + " " + std::to_string(pct)
        + " " + std::to_string(avg) + " " + std::to_string(median)
        + " " + std::to_string(agg.habits) + " " + std::to_string(agg.habitSum)
        + " " + std::to_string(agg.bestStreak);
}

std::string formatPlan(const AppState &state, int budget) {
    std::vector<Row> rows = sortForPlan(openCandidates(state));
    PlanResult picked = pickWithin(rows, budget);
    std::string out = "PLAN " + std::to_string(picked.placed.size()) + " "
        + std::to_string(picked.used) + " " + std::to_string(budget - picked.used);
    for (std::size_t index = 0; index < picked.placed.size(); ++index) {
        out += "\nT " + picked.placed[index].id + " "
            + std::to_string(picked.placed[index].cursor) + " "
            + std::to_string(picked.placed[index].left);
    }
    for (std::size_t index = 0; index < picked.skipped.size(); ++index) {
        out += "\nS " + picked.skipped[index].id + " "
            + std::to_string(picked.skipped[index].left);
    }
    return out;
}

std::string formatTop(const AppState &state, int limit) {
    std::vector<Row> rows = rankTasks(collectTasks(state, ""));
    const int total = static_cast<int>(rows.size());
    const int shown = total < limit ? total : limit;
    std::string out = "TOP " + std::to_string(shown);
    for (int index = 0; index < shown; ++index) {
        const Task &task = rows[index].task;
        const int pct = task.done * 100 / task.dur;
        out += "\n" + std::to_string(index + 1) + " " + rows[index].id + " "
            + std::to_string(task.prio) + " " + std::to_string(task.done) + " "
            + std::to_string(task.dur) + " " + std::to_string(pct);
    }
    return out;
}
