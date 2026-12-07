#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

std::vector<Row> collectTasks(const AppState &state, const std::string &status) {
    std::vector<Row> rows;
    for (std::size_t index = 0; index < state.tasks.size(); ++index) {
        Row row;
        row.id = state.tasks[index].id;
        row.task = state.tasks[index];
        row.left = remaining(row.task);
        if (status.empty() || taskStatus(row.task) == status) {
            rows.push_back(row);
        }
    }
    return rows;
}

std::vector<Row> openCandidates(const AppState &state) {
    std::vector<Row> rows;
    std::vector<Row> all = collectTasks(state, "OPEN");
    for (std::size_t index = 0; index < all.size(); ++index) {
        const int left = remaining(all[index].task);
        if (left > 0) {
            rows.push_back(all[index]);
        }
    }
    return rows;
}

Totals totals(const AppState &state) {
    Totals agg;
    agg.count = static_cast<int>(state.tasks.size());
    agg.done = 0;
    agg.open = 0;
    agg.totalDur = 0;
    agg.totalDone = 0;
    agg.habits = static_cast<int>(state.habits.size());
    agg.habitSum = 0;
    agg.bestStreak = 0;
    for (std::size_t index = 0; index < state.tasks.size(); ++index) {
        const Task &task = state.tasks[index];
        agg.totalDur += task.dur;
        agg.totalDone += task.done;
        agg.durations.push_back(task.dur);
        if (taskStatus(task) == "DONE") {
            agg.done += 1;
        }
    }
    agg.open = agg.count - agg.done;
    for (std::size_t index = 0; index < state.habits.size(); ++index) {
        const Habit &habit = state.habits[index];
        agg.habitSum += habit.count;
        if (habit.best > agg.bestStreak) {
            agg.bestStreak = habit.best;
        }
    }
    return agg;
}
