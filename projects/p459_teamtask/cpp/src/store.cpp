#include "app.hpp"

Store new_store() {
    Store store;
    store.now = 0;
    store.seq = 0;
    return store;
}

Task copy_task(const Task &task) {
    Task copy;
    copy.id = task.id;
    copy.title = task.title;
    copy.assignee = task.assignee;
    copy.priority = task.priority;
    copy.deadline = task.deadline;
    copy.estimate = task.estimate;
    copy.logged = task.logged;
    copy.status = task.status;
    return copy;
}

Task *find_task(Store &store, const std::string &tid) {
    std::map<std::string, Task>::iterator it = store.tasks.find(tid);
    if (it == store.tasks.end()) {
        return NULL;
    }
    return &it->second;
}

Member *find_member(Store &store, const std::string &mid) {
    std::map<std::string, Member>::iterator it = store.members.find(mid);
    if (it == store.members.end()) {
        return NULL;
    }
    return &it->second;
}

int progress_of(const Task &task) {
    if (task.estimate <= 0) {
        return 0;
    }
    int value = (task.logged * 100) / task.estimate;
    if (value > 100) {
        return 100;
    }
    return value;
}

int bump_seq(Store &store) {
    store.seq = store.seq + 1;
    return store.seq;
}
