#include "app.h"

Task g_tasks[TASK_CAP] = {{0}};
int g_task_count = 0;
char g_projects[PROJECT_CAP][FIELD_MAX] = {{0}};
int g_project_count = 0;
UndoEntry g_hist[HIST_CAP] = {{0}};
int g_hist_count = 0;

void copy_field(char *dst, size_t cap, const char *src) {
  size_t i = 0;
  while (src[i] != '\0' && i + 1 < cap) {
    dst[i] = src[i];
    i += 1;
  }
  dst[i] = '\0';
}

void reset_store(void) {
  g_task_count = 0;
  g_project_count = 0;
}

int find_index(const char *tid) {
  int i = 0;
  while (i < g_task_count) {
    if (strcmp(g_tasks[i].id, tid) == 0) {
      return i;
    }
    i += 1;
  }
  return -1;
}

Task *find_task(const char *tid) {
  int idx = find_index(tid);
  if (idx < 0) {
    return NULL;
  }
  return &g_tasks[idx];
}

bool project_exists(const char *name) {
  int i = 0;
  while (i < g_project_count) {
    if (strcmp(g_projects[i], name) == 0) {
      return true;
    }
    i += 1;
  }
  return false;
}

void touch_project(const char *name) {
  if (!project_exists(name) && g_project_count < PROJECT_CAP) {
    copy_field(g_projects[g_project_count], FIELD_MAX, name);
    g_project_count += 1;
  }
}

bool insert_task(const Task *rec) {
  if (g_task_count >= TASK_CAP) {
    return false;
  }
  g_tasks[g_task_count] = *rec;
  g_task_count += 1;
  touch_project(rec->project);
  return true;
}

bool restore_task(const Task *rec) {
  if (g_task_count >= TASK_CAP || find_index(rec->id) >= 0) {
    return false;
  }
  g_tasks[g_task_count] = *rec;
  g_task_count += 1;
  touch_project(rec->project);
  return true;
}

bool replace_at(int idx, const Task *rec) {
  if (idx < 0 || idx >= g_task_count) {
    return false;
  }
  g_tasks[idx] = *rec;
  return true;
}

bool remove_at(int idx) {
  if (idx < 0 || idx >= g_task_count) {
    return false;
  }
  int i = idx;
  while (i + 1 < g_task_count) {
    g_tasks[i] = g_tasks[i + 1];
    i += 1;
  }
  g_task_count -= 1;
  return true;
}

bool remove_by_id(const char *tid) {
  return remove_at(find_index(tid));
}

int total_tasks(void) {
  return g_task_count;
}

int project_total(const char *name) {
  int count = 0;
  int i = 0;
  while (i < g_task_count) {
    if (strcmp(g_tasks[i].project, name) == 0) {
      count += 1;
    }
    i += 1;
  }
  return count;
}
