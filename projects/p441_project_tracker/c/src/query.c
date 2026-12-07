#include "app.h"

static bool matches(const Task *task, const char *project, const char *status, int minpri, bool has_minpri) {
  if (strcmp(task->project, project) != 0) {
    return false;
  }
  if (status != NULL && strcmp(task->status, status) != 0) {
    return false;
  }
  if (has_minpri && task->pri < minpri) {
    return false;
  }
  return true;
}

static int compare_id(const void *left, const void *right) {
  const Task *a = *(const Task * const *)left;
  const Task *b = *(const Task * const *)right;
  return strcmp(a->id, b->id);
}

static void print_row(const Task *task) {
  printf("ROW %s %s %d %d %d %s %s %d\n", task->id, task->project, task->pri,
         task->est, task->act, task->status, task->assignee, task->revs);
}

void cmd_list(char **toks, int ntok) {
  if (ntok < 2 || ntok > 4) {
    printf("ERR ARG\n");
    return;
  }
  if (!valid_project(toks[1])) {
    printf("ERR ARG\n");
    return;
  }
  const char *status = NULL;
  int minpri = 0;
  bool has_minpri = false;
  if (ntok >= 3) {
    if (!valid_status(toks[2])) {
      printf("ERR ARG\n");
      return;
    }
    status = toks[2];
  }
  if (ntok == 4) {
    if (!parse_range(toks[3], 1, 5, &minpri)) {
      printf("ERR ARG\n");
      return;
    }
    has_minpri = true;
  }
  if (!project_exists(toks[1])) {
    printf("ERR NOTFOUND\n");
    return;
  }
  Task *rows[TASK_CAP];
  int count = 0;
  int idx = 0;
  while (idx < g_task_count) {
    if (matches(&g_tasks[idx], toks[1], status, minpri, has_minpri)) {
      rows[count] = &g_tasks[idx];
      count += 1;
    }
    idx += 1;
  }
  if (count > 1) {
    qsort(rows, (size_t)count, sizeof(Task *), compare_id);
  }
  int pos = 0;
  while (pos < count) {
    print_row(rows[pos]);
    pos += 1;
  }
  printf("END %d\n", count);
}
