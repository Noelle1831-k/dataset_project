#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool idLess(const Task &first, const Task &second) {
    return first.id < second.id;
}

bool scheduleLess(const Task &first, const Task &second) {
    if (first.start != second.start) {
        return first.start < second.start;
    }
    return first.id < second.id;
}
}  // namespace

Task *engine::findTask(Registry &registry, const string &id) {
    auto found = registry.tasks.find(id);
    if (found == registry.tasks.end()) {
        return nullptr;
    }
    return &found->second;
}

void engine::registerTask(Registry &registry, const Task &task) {
    registry.tasks[task.id] = task;
    registry.revision += 1;
}

void engine::replaceTask(Registry &registry, const Task &task) {
    registry.tasks[task.id] = task;
    registry.revision += 1;
}

bool engine::deleteTask(Registry &registry, const string &id) {
    auto found = registry.tasks.find(id);
    if (found == registry.tasks.end()) {
        return false;
    }
    registry.tasks.erase(found);
    registry.revision += 1;
    return true;
}

vector<Task> engine::allTasks(const Registry &registry) {
    vector<Task> tasks;
    tasks.reserve(registry.tasks.size());
    for (const auto &item : registry.tasks) {
        tasks.push_back(item.second);
    }
    sort(tasks.begin(), tasks.end(), idLess);
    return tasks;
}

Snapshot engine::snapshotRegistry(const Registry &registry) {
    Snapshot snapshot;
    snapshot.revision = registry.revision;
    snapshot.tasks = allTasks(registry);
    return snapshot;
}

void engine::restoreRegistry(Registry &registry, const Snapshot &snapshot) {
    registry.tasks.clear();
    for (const Task &task : snapshot.tasks) {
        registry.tasks[task.id] = task;
    }
    registry.revision = snapshot.revision;
}

const Task *engine::findConflict(const Registry &registry, const Task &candidate,
                                 const string &excludeId) {
    vector<Task> ordered = allTasks(registry);
    sort(ordered.begin(), ordered.end(), scheduleLess);
    for (const Task &task : ordered) {
        if (task.id == excludeId || task.id == candidate.id) {
            continue;
        }
        if (overlaps(candidate, task)) {
            return findTask(const_cast<Registry &>(registry), task.id);
        }
    }
    return nullptr;
}

map<TaskState, int> engine::statusCounts(const Registry &registry) {
    map<TaskState, int> counts;
    counts[TaskState::Planned] = 0;
    counts[TaskState::Done] = 0;
    counts[TaskState::Skipped] = 0;
    for (const auto &item : registry.tasks) {
        counts[item.second.status] += 1;
    }
    return counts;
}

i64 engine::plannedCount(const Registry &registry) {
    i64 total = 0;
    for (const auto &item : registry.tasks) {
        if (item.second.status == TaskState::Planned) {
            ++total;
        }
    }
    return total;
}
