#include "app.hpp"

const char *STATUS_OPEN = "OPEN";
const char *STATUS_ACTIVE = "ACTIVE";
const char *STATUS_DONE = "DONE";

Task makeTask(const std::string &tid, const std::string &name,
              const std::string &category, int deadline, int estimate)
{
    Task task;
    task.tid = tid;
    task.name = name;
    task.category = category;
    task.deadline = deadline;
    task.estimate = estimate;
    task.spent = 0;
    task.status = STATUS_OPEN;
    task.doneDay = NO_DAY;
    return task;
}

bool taskFinished(const Task &task)
{
    return task.status == STATUS_DONE;
}

bool taskOverdue(const Task &task)
{
    if (task.status != STATUS_DONE) {
        return false;
    }
    return task.doneDay > task.deadline;
}

int Store::size() const
{
    return static_cast<int>(tasks.size());
}

bool Store::has(const std::string &tid) const
{
    return index.find(tid) != index.end();
}

Task *Store::find(const std::string &tid)
{
    std::map<std::string, int>::iterator it = index.find(tid);
    if (it == index.end()) {
        return NULL;
    }
    std::size_t pos = static_cast<std::size_t>(it->second);
    if (pos >= tasks.size()) {
        throw std::out_of_range("stale index entry");
    }
    return &tasks[pos];
}

bool Store::insert(const Task &task)
{
    if (has(task.tid) || size() >= MAX_TASKS) {
        return false;
    }
    index[task.tid] = size();
    tasks.push_back(task);
    return true;
}

bool Store::remove(const std::string &tid)
{
    std::map<std::string, int>::iterator it = index.find(tid);
    if (it == index.end()) {
        return false;
    }
    std::size_t pos = static_cast<std::size_t>(it->second);
    if (pos >= tasks.size()) {
        throw std::out_of_range("stale index entry");
    }
    tasks.erase(tasks.begin() + static_cast<std::ptrdiff_t>(pos));
    reindexFrom(pos);
    return true;
}

void Store::reindexFrom(std::size_t start)
{
    std::size_t i = start;
    while (i < tasks.size()) {
        index[tasks[i].tid] = static_cast<int>(i);
        i += 1;
    }
}

std::vector<Task> Store::snapshot() const
{
    std::vector<Task> frame;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        frame.push_back(tasks[i]);
    }
    return frame;
}

void Store::restore(const std::vector<Task> &frame)
{
    tasks = frame;
    index.clear();
    reindexFrom(0);
}

std::map<std::string, int> Store::statusCounts() const
{
    std::map<std::string, int> counts;
    counts[STATUS_OPEN] = 0;
    counts[STATUS_ACTIVE] = 0;
    counts[STATUS_DONE] = 0;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        counts[tasks[i].status] += 1;
    }
    return counts;
}
