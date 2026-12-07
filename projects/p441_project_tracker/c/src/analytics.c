#include "app.h"

static int compare_est(const void *left, const void *right) {
  int a = *(const int *)left;
  int b = *(const int *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

long long median_estimate(const char *project) {
  int values[TASK_CAP];
  int n = 0;
  int idx = 0;
  while (idx < g_task_count) {
    if (strcmp(g_tasks[idx].project, project) == 0) {
      values[n] = g_tasks[idx].est;
      n += 1;
    }
    idx += 1;
  }
  if (n == 0) {
    return 0;
  }
  qsort(values, (size_t)n, sizeof(int), compare_est);
  int mid = n / 2;
  if (n % 2 == 1) {
    return (long long)values[mid];
  }
  return ((long long)values[mid - 1] + (long long)values[mid]) / 2;
}

void summarize(const char *project, Stats *out) {
  memset(out, 0, sizeof(*out));
  long long pri_sum = 0;
  int idx = 0;
  while (idx < g_task_count) {
    const Task *task = &g_tasks[idx];
    if (strcmp(task->project, project) == 0) {
      out->n += 1;
      if (strcmp(task->status, "DONE") == 0) {
        out->done += 1;
      }
      out->est += task->est;
      out->act += task->act;
      pri_sum += task->pri;
      if (task->act > task->est) {
        out->over += 1;
      }
    }
    idx += 1;
  }
  out->open = out->n - out->done;
  if (out->n > 0) {
    out->avgpri = pri_sum / out->n;
  }
  out->medest = median_estimate(project);
  if (out->est > 0) {
    out->effbp = (out->act * 10000LL) / out->est;
  }
}

void format_stats(const char *project, const Stats *s, char *out, size_t cap) {
  snprintf(out, cap,
           "STATS %s n=%lld done=%lld open=%lld est=%lld act=%lld "
           "avgpri=%lld medest=%lld over=%lld effbp=%lld",
           project, s->n, s->done, s->open, s->est, s->act, s->avgpri,
           s->medest, s->over, s->effbp);
}

void cmd_stats(char **toks, int ntok) {
  if (ntok != 2) {
    printf("ERR ARG\n");
    return;
  }
  if (!valid_project(toks[1])) {
    printf("ERR ARG\n");
    return;
  }
  if (!project_exists(toks[1])) {
    printf("ERR NOTFOUND\n");
    return;
  }
  Stats stats;
  summarize(toks[1], &stats);
  char report[512];
  format_stats(toks[1], &stats, report, sizeof(report));
  printf("%s\n", report);
}
