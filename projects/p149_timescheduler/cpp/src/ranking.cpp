#include "app.hpp"

#include <algorithm>

long long urgencyScore(const Task &task) {
    long long priorityPart = static_cast<long long>(task.priority) * 10000;
    long long deadlinePart = static_cast<long long>(task.deadline) / 10;
    long long durationPart = static_cast<long long>(task.duration) / 2;
    return priorityPart - deadlinePart - durationPart;
}

static bool rankBefore(const Task *first, const Task *second) {
    long long firstScore = urgencyScore(*first);
    long long secondScore = urgencyScore(*second);
    if (firstScore != secondScore) {
        return firstScore > secondScore;
    }
    if (first->deadline != second->deadline) {
        return first->deadline < second->deadline;
    }
    return first->id < second->id;
}

std::vector<std::string> rankCommand(State &state,
                                     const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    long long limitValue = 0;
    if (!parseUint(tokens[1], 1, 500, limitValue)) {
        return {"ERR ARG"};
    }
    int limit = static_cast<int>(limitValue);
    std::vector<Task *> tasks = pendingTasks(state);
    std::sort(tasks.begin(), tasks.end(), rankBefore);
    int count = 0;
    while (count < limit && count < static_cast<int>(tasks.size())) {
        count += 1;
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(count));
    for (int index = 0; index < count; index += 1) {
        Task *task = tasks[static_cast<size_t>(index)];
        long long score = urgencyScore(*task);
        lines.push_back("R " + std::to_string(index + 1) + " " + task->id +
                        " " + std::to_string(task->priority) + " " +
                        std::to_string(task->duration) + " " +
                        std::to_string(task->deadline) + " " +
                        std::to_string(score));
    }
    return lines;
}
