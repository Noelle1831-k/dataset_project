#include "app.hpp"

#include <algorithm>

long long score(const Task &task) {
    long long base = task.prio * 1000;
    if (task.status == STATUS_DONE) {
        base -= 500;
    }
    long long slack = 500 - task.deadline / 2;
    if (slack < 0) {
        slack = 0;
    }
    long long bonus = 200 - task.dur / 50;
    return base + slack + bonus;
}

static bool rank_less(const Task &left, const Task &right) {
    long long left_score = score(left);
    long long right_score = score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.prio != right.prio) {
        return left.prio > right.prio;
    }
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline;
    }
    return left.id < right.id;
}

std::vector<std::string> ranked(const Store &state, long long limit) {
    std::vector<Task> tasks = state.tasks;
    std::sort(tasks.begin(), tasks.end(), rank_less);
    long long size = static_cast<long long>(tasks.size());
    if (limit < size) {
        size = limit;
    }
    std::vector<std::string> rows;
    for (long long i = 0; i < size; i += 1) {
        const Task &task = tasks[static_cast<std::size_t>(i)];
        std::string row = std::to_string(i + 1);
        row += " ";
        row += task.id;
        row += " ";
        row += std::to_string(score(task));
        rows.push_back(row);
    }
    return rows;
}

std::vector<std::string> top_k(const Store &state, long long limit) {
    std::vector<std::string> rows = ranked(state, limit);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(rows[i]);
    }
    return lines;
}
