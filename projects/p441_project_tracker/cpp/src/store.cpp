#include "app.hpp"

vector<Task> g_tasks;
vector<string> g_projects;
vector<UndoEntry> g_hist;

const size_t kTaskCap = 8192;
const size_t kProjectCap = 2048;

void reset_store() {
  g_tasks.clear();
  g_projects.clear();
}

int find_index(const string &tid) {
  for (size_t i = 0; i < g_tasks.size(); i += 1) {
    if (g_tasks[i].id == tid) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

Task *find_task(const string &tid) {
  int idx = find_index(tid);
  if (idx < 0) {
    return nullptr;
  }
  return &g_tasks[static_cast<size_t>(idx)];
}

bool project_exists(const string &name) {
  for (size_t i = 0; i < g_projects.size(); i += 1) {
    if (g_projects[i] == name) {
      return true;
    }
  }
  return false;
}

void touch_project(const string &name) {
  if (!project_exists(name) && g_projects.size() < kProjectCap) {
    g_projects.push_back(name);
  }
}

bool insert_task(const Task &rec) {
  if (g_tasks.size() >= kTaskCap) {
    return false;
  }
  g_tasks.push_back(rec);
  touch_project(rec.project);
  return true;
}

bool restore_task(const Task &rec) {
  if (g_tasks.size() >= kTaskCap || find_index(rec.id) >= 0) {
    return false;
  }
  g_tasks.push_back(rec);
  touch_project(rec.project);
  return true;
}

bool replace_at(int idx, const Task &rec) {
  if (idx < 0 || idx >= static_cast<int>(g_tasks.size())) {
    return false;
  }
  g_tasks[static_cast<size_t>(idx)] = rec;
  return true;
}

bool remove_at(int idx) {
  if (idx < 0 || idx >= static_cast<int>(g_tasks.size())) {
    return false;
  }
  g_tasks.erase(g_tasks.begin() + idx);
  return true;
}

bool remove_by_id(const string &tid) {
  return remove_at(find_index(tid));
}

int total_tasks() {
  return static_cast<int>(g_tasks.size());
}

int project_total(const string &name) {
  int count = 0;
  for (size_t i = 0; i < g_tasks.size(); i += 1) {
    if (g_tasks[i].project == name) {
      count += 1;
    }
  }
  return count;
}
