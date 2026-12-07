#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::insert(const Task &task) {
  items[task.id] = task;
}

const Task *Registry::get(const string &id) const {
  const auto found = items.find(id);
  return found == items.end() ? nullptr : &found->second;
}

bool Registry::has(const string &id) const {
  return items.find(id) != items.end();
}

void Registry::remove(const string &id) {
  items.erase(id);
}

size_t Registry::count() const {
  return items.size();
}

vector<Task> Registry::all() const {
  vector<Task> result;
  result.reserve(items.size());
  for (const auto &entry : items) {
    result.push_back(entry.second);
  }
  return result;
}

vector<Task> Registry::ranked() const {
  vector<Task> result = all();
  sort(result.begin(), result.end(), [](const Task &left, const Task &right) {
    if (left.pri != right.pri) {
      return left.pri > right.pri;
    }
    if (left.dur != right.dur) {
      return left.dur < right.dur;
    }
    return left.id < right.id;
  });
  return result;
}

map<string, Task> Registry::export_state() const {
  return items;
}

void Registry::load_state(const map<string, Task> &state) {
  items = state;
}

void Registry::totals(int &planned, int &span) const {
  planned = 0;
  span = 0;
  if (items.empty()) {
    return;
  }
  int first = -1;
  int last = -1;
  for (const auto &entry : items) {
    const Task &task = entry.second;
    planned += task.dur;
    if (first < 0 || task.start < first) {
      first = task.start;
    }
    if (last < 0 || task.start + task.dur > last) {
      last = task.start + task.dur;
    }
  }
  span = last - first;
}
