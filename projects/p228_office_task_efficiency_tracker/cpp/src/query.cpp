#include "app.hpp"

#include <algorithm>

static bool validStatus(const std::string &status)
{
    return status == STATUS_OPEN || status == STATUS_ACTIVE || status == STATUS_DONE;
}

bool matchesFilter(const Task &task, const std::string &category,
                   const std::string &status, bool wildCategory,
                   bool wildStatus)
{
    if (!wildCategory && task.category != category) {
        return false;
    }
    if (!wildStatus && task.status != status) {
        return false;
    }
    return true;
}

std::vector<Task> selectTasks(const Store &storeObj, const std::string &category,
                              bool wildCategory, const std::string &status,
                              bool wildStatus)
{
    std::vector<Task> picked;
    for (std::size_t i = 0; i < storeObj.tasks.size(); i += 1) {
        const Task &task = storeObj.tasks[i];
        if (matchesFilter(task, category, status, wildCategory, wildStatus)) {
            picked.push_back(task);
        }
    }
    return picked;
}

bool compareListing(const Task &left, const Task &right)
{
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline;
    }
    return left.tid < right.tid;
}

std::vector<Task> sortListing(const std::vector<Task> &tasks)
{
    std::vector<Task> ordered = tasks;
    std::sort(ordered.begin(), ordered.end(), compareListing);
    return ordered;
}

std::string formatTask(const Task &task)
{
    std::string line = "TASK " + task.tid + " " + task.name + " " + task.category;
    line += " " + task.status + " " + std::to_string(task.deadline);
    line += " " + std::to_string(task.estimate) + " " + std::to_string(task.spent);
    line += " " + std::to_string(task.doneDay) + " " + std::to_string(scoreOf(task));
    return line;
}

Outcome runList(Store &storeObj, const std::vector<std::string> &args)
{
    if (args.size() != 2) {
        return errResult("ARG");
    }
    std::string category;
    std::string status;
    bool okCategory = parseFilter(args[0], category);
    bool okStatus = parseFilter(args[1], status);
    if (!okCategory || !okStatus) {
        return errResult("ARG");
    }
    if (!status.empty() && !validStatus(status)) {
        return errResult("ARG");
    }
    std::vector<Task> picked = sortListing(selectTasks(
        storeObj, category, category.empty(), status, status.empty()));
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(static_cast<int>(picked.size())));
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back(formatTask(picked[i]));
    }
    lines.push_back("END");
    return okResult(lines);
}
