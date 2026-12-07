#include "app.hpp"

std::size_t Store::count() const {
    return tasks.size();
}

std::size_t Store::index_of(int id) const {
    std::size_t low = 0;
    std::size_t high = tasks.size();
    while (low < high) {
        std::size_t mid = low + (high - low) / 2;
        if (tasks[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (low < tasks.size() && tasks[low].id == id) {
        return low;
    }
    return tasks.size();
}

bool Store::has(int id) const {
    return index_of(id) != tasks.size();
}

const Task *Store::find(int id) const {
    std::size_t index = index_of(id);
    if (index == tasks.size()) {
        return 0;
    }
    return &tasks[index];
}

bool Store::insert(const Task &task) {
    if (tasks.size() >= static_cast<std::size_t>(CAP_TASKS)) {
        return false;
    }
    std::size_t low = 0;
    std::size_t high = tasks.size();
    while (low < high) {
        std::size_t mid = low + (high - low) / 2;
        if (tasks[mid].id < task.id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (low < tasks.size() && tasks[low].id == task.id) {
        return false;
    }
    tasks.insert(tasks.begin() + static_cast<std::ptrdiff_t>(low), task);
    return true;
}

bool Store::replace(const Task &task) {
    std::size_t index = index_of(task.id);
    if (index == tasks.size()) {
        return false;
    }
    tasks[index] = task;
    return true;
}

bool Store::remove(int id) {
    std::size_t index = index_of(id);
    if (index == tasks.size()) {
        return false;
    }
    tasks.erase(tasks.begin() + static_cast<std::ptrdiff_t>(index));
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        std::vector<int> &deps = tasks[i].deps;
        std::vector<int> trimmed;
        for (std::size_t j = 0; j < deps.size(); j += 1) {
            if (deps[j] != id) {
                trimmed.push_back(deps[j]);
            }
        }
        deps = trimmed;
    }
    return true;
}

std::vector<int> Store::sorted_ids() const {
    std::vector<int> ids;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        ids.push_back(tasks[i].id);
    }
    return ids;
}
