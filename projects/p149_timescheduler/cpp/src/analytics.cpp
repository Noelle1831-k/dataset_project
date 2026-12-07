#include "app.hpp"

#include <algorithm>

static int medianDuration(const std::vector<Task> &tasks) {
    if (tasks.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (size_t index = 0; index < tasks.size(); index += 1) {
        values.push_back(tasks[index].duration);
    }
    std::sort(values.begin(), values.end());
    size_t middle = (values.size() - 1) / 2;
    return values[middle];
}

static int utilizationBps(const State &state) {
    if (!state.hasPlan) {
        return 0;
    }
    int width = state.lastEnd - state.lastStart;
    if (width <= 0) {
        return 0;
    }
    return state.lastUsed * 10000 / width;
}

std::vector<std::string> statsCommand(State &state,
                                      const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR ARG"};
    }
    int total = static_cast<int>(state.tasks.size());
    int pending = static_cast<int>(pendingTasks(state).size());
    int done = static_cast<int>(doneTasks(state).size());
    int scheduled = countScheduled(state);
    int minutes = 0;
    for (size_t index = 0; index < state.tasks.size(); index += 1) {
        minutes += state.tasks[index].duration;
    }
    int average = total > 0 ? minutes / total : 0;
    int median = medianDuration(state.tasks);
    int utilization = utilizationBps(state);
    std::string line = "STATS " + std::to_string(total) + " " +
        std::to_string(pending) + " " + std::to_string(done) + " " +
        std::to_string(scheduled) + " " + std::to_string(minutes) + " " +
        std::to_string(average) + " " + std::to_string(median) + " " +
        std::to_string(utilization);
    return {line};
}
