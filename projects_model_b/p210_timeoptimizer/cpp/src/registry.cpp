#include "common.hpp"

namespace engine {

using namespace std;

Task *Registry::get(const string &ident) {
    auto it = tasks_.find(ident);
    return it == tasks_.end() ? nullptr : &it->second;
}

const Task *Registry::get(const string &ident) const {
    auto it = tasks_.find(ident);
    return it == tasks_.end() ? nullptr : &it->second;
}

Task &Registry::require(const string &ident) {
    Task *task = get(ident);
    if (task == nullptr) throw DomainException{"NOT_FOUND"};
    return *task;
}

void Registry::insert(const Task &task) {
    if (tasks_.count(task.ident) > 0) throw DomainException{"CONFLICT"};
    if (static_cast<int>(tasks_.size()) >= MAX_TASKS) throw DomainException{"LIMIT"};
    tasks_[task.ident] = dom_clone(task);
}

void Registry::replace(const Task &task) {
    if (tasks_.count(task.ident) == 0) throw DomainException{"NOT_FOUND"};
    tasks_[task.ident] = dom_clone(task);
}

pair<Task, int> Registry::remove(const string &ident) {
    auto it = tasks_.find(ident);
    if (it == tasks_.end()) throw DomainException{"NOT_FOUND"};
    Task removed = dom_clone(it->second);
    tasks_.erase(it);
    int detached = 0;
    for (auto &entry : tasks_) {
        auto &deps = entry.second.deps;
        auto before = deps.size();
        deps.erase(std::remove(deps.begin(), deps.end(), ident), deps.end());
        if (deps.size() != before) ++detached;
    }
    return {removed, detached};
}

vector<Task> Registry::all_tasks() const {
    vector<Task> result;
    result.reserve(tasks_.size());
    for (const auto &entry : tasks_) result.push_back(dom_clone(entry.second));
    return result;
}

vector<string> Registry::missing_deps(const vector<string> &deps) const {
    vector<string> missing;
    for (const string &dep : deps) {
        if (tasks_.count(dep) == 0) missing.push_back(dep);
    }
    return missing;
}

void Registry::clear() {
    tasks_.clear();
}

bool reg_creates_cycle(const vector<Task> &tasks, const string &ident,
                       const vector<string> &deps) {
    map<string, vector<string>> graph;
    for (const Task &task : tasks) graph[task.ident] = task.deps;
    graph[ident] = deps;
    vector<string> stack = deps;
    set<string> seen;
    while (!stack.empty()) {
        string node = stack.back();
        stack.pop_back();
        if (node == ident) return true;
        if (!seen.insert(node).second) continue;
        auto it = graph.find(node);
        if (it != graph.end()) stack.insert(stack.end(), it->second.begin(), it->second.end());
    }
    return false;
}

}  // namespace engine
