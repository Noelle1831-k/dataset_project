#include "app.hpp"

using namespace std;

int taskEnd(const Task &task) {
    if (task.slot <= 0) {
        return 0;
    }
    return task.slot + task.duration;
}

string taskStatus(const Task &task) {
    if (task.progress >= 100) {
        return "done";
    } else if (task.progress >= 70) {
        return "progressing";
    } else if (task.progress >= 30) {
        return "active";
    }
    return "plan";
}

int findTask(const Store &store, int id) {
    for (size_t i = 0; i < store.tasks.size(); i++) {
        if (store.tasks[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

Task *findTask(Store &store, int id) {
    int index = findTask(static_cast<const Store &>(store), id);
    if (index < 0) {
        return nullptr;
    }
    return &store.tasks[(size_t)index];
}

void addTask(Store &store, const Task &task) {
    store.tasks.push_back(task);
}

bool removeTask(Store &store, int id) {
    int index = findTask(static_cast<const Store &>(store), id);
    if (index < 0) {
        return false;
    }
    store.tasks.erase(store.tasks.begin() + index);
    return true;
}

vector<Task *> orderedTasks(Store &store) {
    vector<Task *> ordered;
    for (size_t i = 0; i < store.tasks.size(); i++) {
        ordered.push_back(&store.tasks[i]);
    }
    sort(ordered.begin(), ordered.end(), [](const Task *left, const Task *right) {
        return left->id < right->id;
    });
    return ordered;
}

int freeSlot(const Store &store, int id, int start, int duration) {
    for (size_t i = 0; i < store.tasks.size(); i++) {
        const Task &other = store.tasks[i];
        if (other.id == id || other.slot <= 0) {
            continue;
        }
        if (start < taskEnd(other) && other.slot < start + duration) {
            return start + 1;
        }
    }
    return start;
}
