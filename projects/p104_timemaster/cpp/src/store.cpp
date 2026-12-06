#include "app.hpp"

Store makeStore() {
    Store db;
    db.seq = 0;
    return db;
}

Task makeTask(const std::string &id, const std::string &name, int priority, int duration, int slot) {
    Task task;
    task.id = id;
    task.name = name;
    task.priority = priority;
    task.duration = duration;
    task.slot = slot;
    return task;
}

int taskCount(const Store &db) {
    return static_cast<int>(db.tasks.size());
}

bool hasTask(const Store &db, const std::string &id) {
    return db.tasks.find(id) != db.tasks.end();
}

Task *getTask(Store &db, const std::string &id) {
    std::map<std::string, Task>::iterator found = db.tasks.find(id);
    if (found == db.tasks.end()) {
        return NULL;
    }
    return &found->second;
}

bool insertTask(Store &db, const Task &task) {
    if (static_cast<int>(db.tasks.size()) >= MAX_TASKS) {
        return false;
    }
    db.tasks[task.id] = task;
    db.seq += 1;
    return true;
}

bool removeTask(Store &db, const std::string &id) {
    std::map<std::string, Task>::iterator found = db.tasks.find(id);
    if (found == db.tasks.end()) {
        return false;
    }
    db.tasks.erase(found);
    db.seq += 1;
    return true;
}

std::vector<Task> allTasks(const Store &db) {
    std::vector<Task> rows;
    std::map<std::string, Task>::const_iterator it = db.tasks.begin();
    while (it != db.tasks.end()) {
        rows.push_back(it->second);
        ++it;
    }
    return rows;
}
