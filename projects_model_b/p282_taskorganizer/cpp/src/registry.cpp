#include "common.hpp"
using namespace std;
using namespace engine;

void engine::Registry::add(const Task &task) {
    if (tasks.count(task.id) != 0) throw CliError("DUP");
    tasks.emplace(task.id, task);
}

Task &engine::Registry::get(const string &id) {
    auto found = tasks.find(id);
    if (found == tasks.end()) throw CliError("NOT_FOUND", Status::NotFound);
    return found->second;
}

Task engine::Registry::remove(const string &id) {
    Task task = get(id);
    tasks.erase(id);
    return task;
}

const Task *engine::Registry::find_conflict(const Task &candidate, const string &exclude) const {
    for (const auto &entry : tasks) {
        const Task &task = entry.second;
        if (task.id == exclude || task.done == 1 || candidate.done == 1) continue;
        if (dom_overlaps(task, candidate)) return &task;
    }
    return nullptr;
}

Registry engine::Registry::clone() const {
    Registry copy;
    for (const auto &entry : tasks) copy.tasks.emplace(entry.first, entry.second);
    return copy;
}

Counts engine::Registry::counters() const {
    Counts values;
    for (const auto &entry : tasks) {
        ++values.total;
        if (entry.second.done) ++values.done;
        else ++values.pending;
    }
    return values;
}

void engine::reg_store(Registry &registry, const Task &task) { registry.add(task); }
Task &engine::reg_lookup(Registry &registry, const string &id) { return registry.get(id); }
Task engine::reg_erase(Registry &registry, const string &id) { return registry.remove(id); }
const Task *engine::reg_conflict(const Registry &registry, const Task &candidate, const string &exclude) {
    return registry.find_conflict(candidate, exclude);
}
Registry engine::reg_copy(const Registry &registry) { return registry.clone(); }
Counts engine::reg_counts(const Registry &registry) { return registry.counters(); }
