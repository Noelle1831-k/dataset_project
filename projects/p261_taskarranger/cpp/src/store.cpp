#include "app.hpp"

#include <algorithm>

std::string Task::render() const {
    return "T " + task_id + " " + category + " " + std::to_string(priority) +
           " " + std::to_string(duration) + " " + std::to_string(start);
}

Task *Store::find(const std::string &task_id) {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].task_id == task_id) {
            return &items[i];
        }
    }
    return nullptr;
}

const Task *Store::find(const std::string &task_id) const {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].task_id == task_id) {
            return &items[i];
        }
    }
    return nullptr;
}

void Store::add(const Task &task) {
    Task *existing = find(task.task_id);
    if (existing != nullptr) {
        *existing = task;
        return;
    }
    items.push_back(task);
}

void Store::remove(const std::string &task_id) {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].task_id == task_id) {
            items.erase(items.begin() + static_cast<std::ptrdiff_t>(i));
            return;
        }
    }
}

std::vector<Task> Store::snapshot() const {
    return items;
}

void Store::restore(const std::vector<Task> &state) {
    items = state;
}

bool Store::overlaps(int start, int duration, const std::string &skip_id) const {
    for (std::size_t i = 0; i < items.size(); i += 1) {
        const Task &task = items[i];
        if (task.task_id == skip_id || task.start < 0) {
            continue;
        }
        if (start < task.start + task.duration && task.start < start + duration) {
            return true;
        }
    }
    return false;
}
