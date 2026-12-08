#include "common.hpp"

namespace engine {

bool Registry::add(const Task &task) {
    if (static_cast<int>(items_.size()) >= MAX_TASKS) {
        return false;
    }
    items_[task.id] = task;
    return true;
}

bool Registry::remove(const std::string &id) {
    auto it = items_.find(id);
    if (it == items_.end()) {
        return false;
    }
    items_.erase(it);
    return true;
}

Task *Registry::get(const std::string &id) {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

const Task *Registry::find(const std::string &id) const {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

int Registry::size() const {
    return static_cast<int>(items_.size());
}

std::vector<std::string> Registry::ids() const {
    std::vector<std::string> out;
    for (const auto &kv : items_) {
        out.push_back(kv.first);
    }
    return out;
}

std::vector<Task> Registry::tasks() const {
    std::vector<Task> out;
    for (const auto &kv : items_) {
        out.push_back(kv.second);
    }
    return out;
}

std::map<std::string, i64> Registry::counts() const {
    std::map<std::string, i64> out{{"TODO", 0}, {"DOING", 0}, {"DONE", 0}, {"BLOCKED", 0}};
    for (const auto &kv : items_) {
        out[kv.second.status] += 1;
    }
    return out;
}

std::map<std::string, i64> Registry::effort() const {
    std::map<std::string, i64> out{{"TODO", 0}, {"DOING", 0}, {"DONE", 0}, {"BLOCKED", 0}};
    for (const auto &kv : items_) {
        out[kv.second.status] += kv.second.est;
    }
    return out;
}

std::map<std::string, Task> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const std::map<std::string, Task> &snap) {
    items_ = snap;
}

}  // namespace engine
