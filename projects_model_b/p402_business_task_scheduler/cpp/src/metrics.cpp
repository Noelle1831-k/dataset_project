#include "common.hpp"

namespace engine {

namespace {

std::vector<int> sortedProgress(const Registry &registry) {
    std::vector<int> values;
    for (const Task &task : registry.all()) {
        values.push_back(task.progress);
    }
    std::sort(values.begin(), values.end());
    return values;
}

i64 integerMean(const std::vector<int> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (int value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 integerMedian(const std::vector<int> &values) {
    if (values.empty()) return 0;
    const std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 0) {
        return (static_cast<i64>(values[middle - 1]) + values[middle]) / 2;
    }
    return values[middle];
}

i64 percentileNearest(const std::vector<int> &values, int percent) {
    if (values.empty()) return 0;
    i64 rank = (static_cast<i64>(percent) * static_cast<i64>(values.size()) + 99) / 100 - 1;
    if (rank < 0) rank = 0;
    return values[static_cast<std::size_t>(rank)];
}

int outliersCount(const std::vector<int> &values) {
    if (values.empty()) return 0;
    const int q1 = values[(values.size() - 1) / 4];
    const int q3 = values[(3 * (values.size() - 1)) / 4];
    const int spread = q3 - q1;
    const int low = q1 - spread;
    const int high = q3 + spread;
    int count = 0;
    for (int value : values) {
        if (value < low || value > high) count += 1;
    }
    return count;
}

std::string teamHeader(const Registry &registry, int shown) {
    const std::vector<int> values = sortedProgress(registry);
    const std::map<std::string, int> counts = registry.countStatus();
    return "LEADERBOARD count=" + std::to_string(shown) +
           " tasks=" + std::to_string(values.size()) +
           " pending=" + std::to_string(counts.at("PENDING")) +
           " active=" + std::to_string(counts.at("ACTIVE")) +
           " done=" + std::to_string(counts.at("DONE")) +
           " mean=" + std::to_string(integerMean(values)) +
           " median=" + std::to_string(integerMedian(values)) +
           " p90=" + std::to_string(percentileNearest(values, 90)) +
           " outliers=" + std::to_string(outliersCount(values));
}

struct OwnerRow {
    std::string owner;
    i64 score;
    int done;
    int active;
    i64 load;
};

std::vector<OwnerRow> ownerRows(const Registry &registry) {
    std::vector<OwnerRow> rows;
    for (const std::string &owner : registry.ownerNames()) {
        int assigned = 0;
        int done = 0;
        i64 progressTotal = 0;
        i64 load = 0;
        for (const std::string &taskId : registry.ownerIds(owner)) {
            const Task *task = registry.find(taskId);
            if (task == nullptr) continue;
            assigned += 1;
            progressTotal += task->progress;
            if (task->progress == 100) done += 1;
            load += static_cast<i64>(task->priority) * task->effort * (100 - task->progress) / 100;
        }
        if (assigned == 0) continue;
        OwnerRow row;
        row.owner = owner;
        row.score = progressTotal * 100 / assigned;
        row.done = done;
        row.active = assigned - done;
        row.load = load;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const OwnerRow &left, const OwnerRow &right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.done != right.done) return left.done > right.done;
        if (left.load != right.load) return left.load < right.load;
        return left.owner < right.owner;
    });
    return rows;
}

}  // namespace

std::vector<std::string> leaderboard(const Registry &registry, int top) {
    const std::vector<OwnerRow> rows = ownerRows(registry);
    const std::size_t limit = std::min(static_cast<std::size_t>(top), rows.size());
    std::vector<std::string> lines;
    lines.push_back(teamHeader(registry, static_cast<int>(limit)));
    for (std::size_t index = 0; index < limit; ++index) {
        const OwnerRow &row = rows[index];
        lines.push_back("RANK rank=" + std::to_string(index + 1) +
                        " owner=" + row.owner +
                        " score=" + std::to_string(row.score) +
                        " done=" + std::to_string(row.done) +
                        " active=" + std::to_string(row.active) +
                        " load=" + std::to_string(row.load));
    }
    return lines;
}

}  // namespace engine
