#include "app.hpp"

using namespace std;

bool has_task(const Store &db, int id) {
    return db.tasks.find(id) != db.tasks.end();
}

Task *find_task(Store &db, int id) {
    map<int, Task>::iterator it = db.tasks.find(id);
    if (it == db.tasks.end()) {
        return NULL;
    }
    return &it->second;
}

bool insert_task(Store &db, const Task &task) {
    if (db.count >= 400) {
        return false;
    }
    if (has_task(db, task.id)) {
        return false;
    }
    db.tasks[task.id] = task;
    db.count += 1;
    return true;
}

bool remove_task(Store &db, int id, Task &out) {
    map<int, Task>::iterator it = db.tasks.find(id);
    if (it == db.tasks.end()) {
        return false;
    }
    out = it->second;
    db.tasks.erase(it);
    db.count -= 1;
    return true;
}

bool replace_task(Store &db, const Task &task) {
    if (!has_task(db, task.id)) {
        return false;
    }
    db.tasks[task.id] = task;
    return true;
}

vector<int> sort_ids(const Store &db) {
    vector<int> ids;
    for (map<int, Task>::const_iterator it = db.tasks.begin(); it != db.tasks.end(); ++it) {
        ids.push_back(it->first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}
