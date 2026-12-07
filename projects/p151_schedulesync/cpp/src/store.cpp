#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

Task::Task()
    : ident(0), title(""), priority(0), start(0), duration(0), tag("") {
}

Task::Task(long long id, const string &name, int prio, int begin,
           int length, const string &label)
    : ident(id), title(name), priority(prio), start(begin),
      duration(length), tag(label) {
}

int Task::finish() const {
    return start + duration;
}

Task Task::clone() const {
    return Task(ident, title, priority, start, duration, tag);
}

bool Store::has(long long ident) const {
    return items.find(ident) != items.end();
}

Task *Store::get(long long ident) {
    auto found = items.find(ident);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

void Store::insert(const Task &task) {
    items[task.ident] = task;
}

bool Store::remove(long long ident) {
    return items.erase(ident) > 0;
}

void Store::replace(const Task &task) {
    items[task.ident] = task;
}

size_t Store::count() const {
    return items.size();
}

vector<Task> Store::allTasks() const {
    vector<Task> result;
    result.reserve(items.size());
    for (const auto &entry : items) {
        result.push_back(entry.second);
    }
    return result;
}
