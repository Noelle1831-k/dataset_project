#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <vector>

bool topCompare(const Row &left, const Row &right) {
    if (left.task.prio != right.task.prio) {
        return left.task.prio > right.task.prio;
    }
    const long long leftScore = static_cast<long long>(left.task.done)
        * static_cast<long long>(right.task.dur);
    const long long rightScore = static_cast<long long>(right.task.done)
        * static_cast<long long>(left.task.dur);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.task.deadline != right.task.deadline) {
        return left.task.deadline < right.task.deadline;
    }
    return left.id < right.id;
}

std::vector<Row> rankTasks(const std::vector<Row> &rows) {
    std::vector<Row> copy = rows;
    std::sort(copy.begin(), copy.end(), topCompare);
    return copy;
}

std::vector<Row> sortForPlan(const std::vector<Row> &rows) {
    std::vector<Row> copy = rows;
    std::sort(copy.begin(), copy.end(), [](const Row &left, const Row &right) {
        if (left.task.prio != right.task.prio) {
            return left.task.prio > right.task.prio;
        }
        if (left.task.deadline != right.task.deadline) {
            return left.task.deadline < right.task.deadline;
        }
        return left.id < right.id;
    });
    return copy;
}

PlanResult pickWithin(const std::vector<Row> &rows, int budget) {
    PlanResult result;
    result.used = 0;
    int cursor = 0;
    for (std::size_t index = 0; index < rows.size(); ++index) {
        const Row &row = rows[index];
        if (row.left <= budget - result.used) {
            Placed placed;
            placed.id = row.id;
            placed.cursor = cursor;
            placed.left = row.left;
            result.placed.push_back(placed);
            cursor += row.left;
            result.used += row.left;
        } else {
            result.skipped.push_back(row);
        }
    }
    return result;
}
