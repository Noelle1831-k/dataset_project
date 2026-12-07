#include "app.hpp"

#include <algorithm>

std::string status_name(int code) {
    if (code == STATUS_PLANNED) {
        return "planned";
    }
    if (code == STATUS_DONE) {
        return "done";
    }
    return "pending";
}

std::string format_task(const Task &task) {
    std::string row = task.id;
    row += " ";
    row += status_name(task.status);
    row += " ";
    row += std::to_string(task.dur);
    row += " ";
    row += std::to_string(task.prio);
    row += " ";
    row += std::to_string(task.deadline);
    row += " ";
    row += std::to_string(task.start);
    row += " ";
    row += std::to_string(task.end);
    return row;
}

int count_status(const Store &state, int code) {
    int total = 0;
    for (std::size_t i = 0; i < state.tasks.size(); i += 1) {
        if (state.tasks[i].status == code) {
            total += 1;
        }
    }
    return total;
}

std::vector<Task> collect_sorted(const Store &state) {
    std::vector<Task> copies = state.tasks;
    std::sort(copies.begin(), copies.end(), [](const Task &left, const Task &right) {
        return left.id < right.id;
    });
    return copies;
}

std::vector<std::string> list_tasks(const Store &state) {
    std::vector<Task> tasks = collect_sorted(state);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(tasks.size()));
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        lines.push_back(format_task(tasks[i]));
    }
    return lines;
}

std::vector<std::pair<long long, long long> > planned_intervals(const Store &state) {
    std::vector<std::pair<long long, long long> > spans;
    for (std::size_t i = 0; i < state.tasks.size(); i += 1) {
        const Task &task = state.tasks[i];
        if (task.status == STATUS_PLANNED) {
            spans.push_back(std::make_pair(task.start, task.end));
        }
    }
    return spans;
}
