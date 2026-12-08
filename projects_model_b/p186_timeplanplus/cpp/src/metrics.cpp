#include "common.hpp"

#include <algorithm>

namespace engine {

namespace {

struct Summary {
    long long tasks = 0;
    long long open = 0;
    long long done = 0;
    long long progress_bp = 0;
    long long priority_mean_x100 = 0;
    long long priority_median = 0;
    long long habits = 0;
    long long checks = 0;
    long long best_streak = 0;
    long long slots = 0;
    long long slot_minutes = 0;
};

Summary summarize(const Registry& registry) {
    Summary summary;
    long long estimates = 0;
    long long completed = 0;
    long long priority_sum = 0;
    std::vector<int> priorities;
    for (const auto& item : registry.tasks) {
        const Task& task = item.second;
        estimates += task.estimate;
        completed += std::min<long long>(task.done, task.estimate);
        priority_sum += task.priority;
        priorities.push_back(task.priority);
        if (task.status() == Status::DONE) {
            ++summary.done;
        } else {
            ++summary.open;
        }
    }
    summary.tasks = static_cast<long long>(registry.task_count());
    if (estimates != 0) {
        summary.progress_bp = completed * 10000 / estimates;
    }
    if (summary.tasks != 0) {
        summary.priority_mean_x100 = priority_sum * 100 / summary.tasks;
    }
    std::sort(priorities.begin(), priorities.end());
    if (!priorities.empty()) {
        summary.priority_median =
            priorities[(priorities.size() - 1) / 2];
    }
    summary.habits = static_cast<long long>(registry.habits.size());
    for (const auto& item : registry.habits) {
        const Habit& habit = item.second;
        summary.checks += habit.checks;
        summary.best_streak = std::max(summary.best_streak, habit.best);
    }
    summary.slots = static_cast<long long>(registry.slots.size());
    for (const Slot& slot : registry.slots) {
        summary.slot_minutes += slot.minutes;
    }
    return summary;
}

}  // namespace

std::string report(const Registry& registry) {
    const Summary values = summarize(registry);
    return "REPORT tasks=" + std::to_string(values.tasks) +
           " open=" + std::to_string(values.open) +
           " done=" + std::to_string(values.done) +
           " progress_bp=" + std::to_string(values.progress_bp) +
           " priority_mean_x100=" + std::to_string(values.priority_mean_x100) +
           " priority_median=" + std::to_string(values.priority_median) +
           " habits=" + std::to_string(values.habits) +
           " checks=" + std::to_string(values.checks) +
           " best_streak=" + std::to_string(values.best_streak) +
           " slots=" + std::to_string(values.slots) +
           " slot_minutes=" + std::to_string(values.slot_minutes);
}

}  // namespace engine
