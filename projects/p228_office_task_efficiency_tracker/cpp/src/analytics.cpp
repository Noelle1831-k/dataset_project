#include "app.hpp"

#include <algorithm>

int meanScore(const std::vector<int> &scores)
{
    if (scores.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t i = 0; i < scores.size(); i += 1) {
        total += scores[i];
    }
    return total / static_cast<int>(scores.size());
}

int medianScore(const std::vector<int> &scores)
{
    if (scores.empty()) {
        return 0;
    }
    std::vector<int> ordered = scores;
    std::sort(ordered.begin(), ordered.end());
    std::size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

void extremes(const std::vector<int> &scores, int &high, int &low)
{
    high = 0;
    low = 0;
    if (scores.empty()) {
        return;
    }
    high = scores[0];
    low = scores[0];
    for (std::size_t i = 1; i < scores.size(); i += 1) {
        if (scores[i] > high) {
            high = scores[i];
        }
        if (scores[i] < low) {
            low = scores[i];
        }
    }
}

std::vector<Task> dueCandidates(const Store &storeObj, int day)
{
    std::vector<Task> picked;
    for (std::size_t i = 0; i < storeObj.tasks.size(); i += 1) {
        const Task &task = storeObj.tasks[i];
        if (taskFinished(task)) {
            continue;
        }
        if (task.deadline > day) {
            continue;
        }
        picked.push_back(task);
    }
    return picked;
}

bool comparePlan(const Task &left, const Task &right)
{
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline;
    }
    if (left.estimate != right.estimate) {
        return left.estimate < right.estimate;
    }
    return left.tid < right.tid;
}

Outcome runStats(Store &storeObj, const std::vector<std::string> &args)
{
    if (!args.empty()) {
        return errResult("ARG");
    }
    std::map<std::string, int> counts = storeObj.statusCounts();
    std::vector<int> scores;
    int spentTotal = 0;
    int estimateTotal = 0;
    int lateCount = 0;
    for (std::size_t i = 0; i < storeObj.tasks.size(); i += 1) {
        const Task &task = storeObj.tasks[i];
        scores.push_back(scoreOf(task));
        spentTotal += task.spent;
        estimateTotal += task.estimate;
        if (taskOverdue(task)) {
            lateCount += 1;
        }
    }
    int high = 0;
    int low = 0;
    extremes(scores, high, low);
    std::vector<std::string> lines;
    lines.push_back("STATS total=" + std::to_string(storeObj.size()) +
                    " done=" + std::to_string(counts[STATUS_DONE]) +
                    " active=" + std::to_string(counts[STATUS_ACTIVE]) +
                    " open=" + std::to_string(counts[STATUS_OPEN]));
    lines.push_back("TIME spent=" + std::to_string(spentTotal) +
                    " est=" + std::to_string(estimateTotal));
    lines.push_back("EFF avg=" + std::to_string(meanScore(scores)) +
                    " median=" + std::to_string(medianScore(scores)) +
                    " max=" + std::to_string(high) +
                    " min=" + std::to_string(low));
    lines.push_back("LATE count=" + std::to_string(lateCount));
    return okResult(lines);
}

Outcome runPlan(Store &storeObj, const std::vector<std::string> &args)
{
    if (args.size() != 2) {
        return errResult("ARG");
    }
    int day = 0;
    int budget = 0;
    if (!parseNonNegative(args[0], day) || !parseNonNegative(args[1], budget)) {
        return errResult("ARG");
    }
    if (budget > MAX_BUDGET) {
        return errResult("ARG");
    }
    std::vector<Task> candidates = dueCandidates(storeObj, day);
    std::sort(candidates.begin(), candidates.end(), comparePlan);
    std::vector<Task> chosen;
    int used = 0;
    int skipped = 0;
    for (std::size_t i = 0; i < candidates.size(); i += 1) {
        const Task &task = candidates[i];
        if (used + task.estimate > budget) {
            skipped += 1;
            continue;
        }
        used += task.estimate;
        chosen.push_back(task);
    }
    std::vector<std::string> lines;
    lines.push_back("PLAN day=" + std::to_string(day) +
                    " budget=" + std::to_string(budget) +
                    " chosen=" + std::to_string(static_cast<int>(chosen.size())) +
                    " used=" + std::to_string(used) +
                    " skipped=" + std::to_string(skipped));
    int pos = 0;
    int cum = 0;
    for (std::size_t i = 0; i < chosen.size(); i += 1) {
        pos += 1;
        cum += chosen[i].estimate;
        lines.push_back("P " + std::to_string(pos) + " " + chosen[i].tid + " " +
                        std::to_string(chosen[i].deadline) + " " +
                        std::to_string(chosen[i].estimate) + " " +
                        std::to_string(cum));
    }
    lines.push_back("END");
    return okResult(lines);
}
