#include "common.hpp"

using namespace std;
using namespace engine;

bool TaskRegistry::add(const Task& task) {
    return data.emplace(task.id, task).second;
}

const Task* TaskRegistry::get(const string& id) const {
    auto found = data.find(id);
    return found == data.end() ? nullptr : &found->second;
}

Task* TaskRegistry::get(const string& id) {
    auto found = data.find(id);
    return found == data.end() ? nullptr : &found->second;
}

bool TaskRegistry::remove(const string& id) {
    return data.erase(id) > 0;
}

vector<Task> TaskRegistry::all() const {
    vector<Task> result;
    result.reserve(data.size());
    for (const auto& entry : data) result.push_back(entry.second);
    return result;
}

Counts TaskRegistry::counts() const {
    Counts result;
    for (const auto& entry : data) {
        const string state = entry.second.status();
        if (state == "OPEN") ++result.open;
        else if (state == "ACTIVE") ++result.active;
        else ++result.done;
    }
    return result;
}

Totals TaskRegistry::totals() const {
    Totals result;
    for (const auto& entry : data) {
        result.estimate += entry.second.estimate;
        result.spent += entry.second.spent;
    }
    return result;
}

unordered_map<string, Task> TaskRegistry::snapshot() const {
    return data;
}

void TaskRegistry::restore(const unordered_map<string, Task>& image) {
    data = image;
}
