#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Task &task) {
    if (tasks.find(task.id) != tasks.end()) {
        return false;
    }
    tasks[task.id] = task;
    return true;
}

bool Registry::replace(const Task &task) {
    auto found = tasks.find(task.id);
    if (found == tasks.end()) {
        return false;
    }
    found->second = task;
    return true;
}

Task *Registry::get(const string &id) {
    auto found = tasks.find(id);
    return found == tasks.end() ? nullptr : &found->second;
}

const Task *Registry::get(const string &id) const {
    auto found = tasks.find(id);
    return found == tasks.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &id) {
    return tasks.erase(id) > 0;
}

vector<Task> Registry::snapshot() const {
    return all_tasks();
}

void Registry::restore(const vector<Task> &state) {
    tasks.clear();
    for (const Task &task : state) {
        tasks[task.id] = task;
    }
}

vector<Task> Registry::all_tasks() const {
    vector<Task> result;
    result.reserve(tasks.size());
    for (const auto &entry : tasks) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Task &left, const Task &right) {
        return left.id < right.id;
    });
    return result;
}

size_t Registry::count() const {
    return tasks.size();
}

bool Registry::valid_ident(const string &id) const {
    return valid_atom(id, 16);
}
