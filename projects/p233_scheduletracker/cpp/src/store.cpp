#include "app.hpp"

#include <algorithm>

Task cloneTask(const Task &task) {
  Task copy = task;
  return copy;
}

long long taskEnd(const Task &task) {
  return task.start + task.dur;
}

Store::Store() {
  for (long long day = 0; day <= MAX_DAY; ++day) {
    byDay.push_back(std::vector<std::string>());
  }
}

bool Store::has(const std::string &taskId) const {
  return tasks.find(taskId) != tasks.end();
}

Task *Store::find(const std::string &taskId) {
  std::map<std::string, Task>::iterator it = tasks.find(taskId);
  if (it == tasks.end()) {
    return 0;
  }
  return &it->second;
}

long long Store::size() const {
  return static_cast<long long>(tasks.size());
}

std::vector<std::string> Store::ids() const {
  std::vector<std::string> result;
  for (std::map<std::string, Task>::const_iterator it = tasks.begin(); it != tasks.end(); ++it) {
    result.push_back(it->first);
  }
  return result;
}

void Store::add(const Task &task) {
  std::vector<std::string> &bucket = byDay[static_cast<std::size_t>(task.day)];
  std::size_t pos = 0;
  while (pos < bucket.size()) {
    Task &other = tasks[bucket[pos]];
    bool after = other.start < task.start
                 || (other.start == task.start && other.id < task.id);
    if (!after) {
      break;
    }
    pos += 1;
  }
  bucket.insert(bucket.begin() + static_cast<std::size_t>(pos), task.id);
  tasks[task.id] = task;
}

bool Store::remove(const std::string &taskId) {
  std::map<std::string, Task>::iterator it = tasks.find(taskId);
  if (it == tasks.end()) {
    return false;
  }
  long long day = it->second.day;
  tasks.erase(it);
  std::vector<std::string> &bucket = byDay[static_cast<std::size_t>(day)];
  for (std::size_t i = 0; i < bucket.size(); ++i) {
    if (bucket[i] == taskId) {
      bucket.erase(bucket.begin() + static_cast<std::size_t>(i));
      break;
    }
  }
  return true;
}

void Store::reindex(const std::string &taskId, long long oldDay) {
  std::vector<std::string> &bucket = byDay[static_cast<std::size_t>(oldDay)];
  for (std::size_t i = 0; i < bucket.size(); ++i) {
    if (bucket[i] == taskId) {
      bucket.erase(bucket.begin() + static_cast<std::size_t>(i));
      break;
    }
  }
  Task *task = find(taskId);
  if (task == 0) {
    return;
  }
  std::vector<std::string> &target = byDay[static_cast<std::size_t>(task->day)];
  std::size_t pos = 0;
  while (pos < target.size()) {
    Task &other = tasks[target[pos]];
    bool after = other.start < task->start
                 || (other.start == task->start && other.id < task->id);
    if (!after) {
      break;
    }
    pos += 1;
  }
  target.insert(target.begin() + static_cast<std::size_t>(pos), taskId);
}

std::vector<Task> Store::dayTasks(long long day) const {
  std::vector<Task> result;
  const std::vector<std::string> &bucket = byDay[static_cast<std::size_t>(day)];
  for (std::size_t i = 0; i < bucket.size(); ++i) {
    std::map<std::string, Task>::const_iterator it = tasks.find(bucket[i]);
    if (it != tasks.end()) {
      result.push_back(it->second);
    }
  }
  return result;
}

std::vector<Task> Store::allTasks() const {
  std::vector<Task> result;
  for (std::map<std::string, Task>::const_iterator it = tasks.begin(); it != tasks.end(); ++it) {
    result.push_back(it->second);
  }
  return result;
}
