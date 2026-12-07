#include "app.hpp"

#include <algorithm>

int scoreOf(const Task &task)
{
    int denom = task.estimate * 2;
    if (task.spent > 0) {
        denom = task.spent;
    }
    if (denom <= 0) {
        return 0;
    }
    int raw = (task.estimate * SCORE_SCALE) / denom;
    if (raw > SCORE_SCALE) {
        raw = SCORE_SCALE;
    }
    if (task.status == STATUS_DONE && taskOverdue(task)) {
        raw -= (task.doneDay - task.deadline) * LATE_PENALTY;
    }
    if (raw < 0) {
        raw = 0;
    }
    return raw;
}

bool compareRank(const Task &left, const Task &right)
{
    int leftScore = scoreOf(left);
    int rightScore = scoreOf(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left.tid < right.tid;
}

std::vector<Task> rankTasks(const std::vector<Task> &tasks, int limit)
{
    std::vector<Task> ordered = tasks;
    std::sort(ordered.begin(), ordered.end(), compareRank);
    std::vector<Task> result;
    int count = 0;
    for (std::size_t i = 0; i < ordered.size(); i += 1) {
        if (count >= limit) {
            break;
        }
        result.push_back(ordered[i]);
        count += 1;
    }
    return result;
}

Outcome runRank(Store &storeObj, const std::vector<std::string> &args)
{
    if (args.size() != 1) {
        return errResult("ARG");
    }
    int limit = 0;
    if (!parsePositive(args[0], limit) || limit > MAX_RANK) {
        return errResult("ARG");
    }
    std::vector<Task> picked = rankTasks(storeObj.tasks, limit);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(static_cast<int>(picked.size())));
    int pos = 1;
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back("R " + std::to_string(pos) + " " + picked[i].tid + " " +
                        std::to_string(scoreOf(picked[i])));
        pos += 1;
    }
    lines.push_back("END");
    return okResult(lines);
}
