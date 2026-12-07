#include "app.h"

#define ACT_CAP 999999

static Task *rank_pool[TASK_CAP] = {NULL};

static int rank_compare(const void *left, const void *right) {
  const Task *a = *(const Task * const *)left;
  const Task *b = *(const Task * const *)right;
  if (a->pri != b->pri) {
    return b->pri - a->pri;
  }
  if (a->act != b->act) {
    return b->act - a->act;
  }
  if (a->est != b->est) {
    return a->est - b->est;
  }
  return strcmp(a->id, b->id);
}

static long long score_of(const Task *task) {
  int act = task->act;
  if (act > ACT_CAP) {
    act = ACT_CAP;
  }
  return (long long)task->pri * 1000000LL + (long long)act;
}

void cmd_rank(char **toks, int ntok) {
  if (ntok != 3) {
    printf("ERR ARG\n");
    return;
  }
  if (!valid_project(toks[1])) {
    printf("ERR ARG\n");
    return;
  }
  int k = 0;
  if (!parse_range(toks[2], 1, 1000, &k)) {
    printf("ERR RANGE\n");
    return;
  }
  if (!project_exists(toks[1])) {
    printf("ERR NOTFOUND\n");
    return;
  }
  int total = 0;
  int idx = 0;
  while (idx < g_task_count) {
    if (strcmp(g_tasks[idx].project, toks[1]) == 0) {
      rank_pool[total] = &g_tasks[idx];
      total += 1;
    }
    idx += 1;
  }
  if (total > 1) {
    qsort(rank_pool, (size_t)total, sizeof(Task *), rank_compare);
  }
  int limit = k;
  if (limit > total) {
    limit = total;
  }
  int pos = 0;
  while (pos < limit) {
    printf("R%d %s %lld\n", pos + 1, rank_pool[pos]->id, score_of(rank_pool[pos]));
    pos += 1;
  }
  printf("END %d\n", total);
}
