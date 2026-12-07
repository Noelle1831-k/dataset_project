#include "app.h"

void format_task(const Task *task, char *out, size_t out_size) {
  snprintf(out, out_size, "T %s %s %lld %lld %lld %s", task->id, task->title,
           task->start, task->dur, task->prio, task->done ? "DONE" : "OPEN");
}

int query_day(Store *store, char **args, int argc) {
  if (argc < 1 || argc > 2) {
    set_error("E_ARG");
    return 0;
  }
  int ok = 0;
  long long day = parse_integer(args[0], &ok);
  if (!ok || !check_day(day)) {
    return 0;
  }
  long long threshold = 1;
  if (argc == 2) {
    threshold = parse_integer(args[1], &ok);
    if (!ok || !check_prio(threshold)) {
      return 0;
    }
  }
  static Task rows[MAX_TASKS];
  int count = store_day_sorted(store, day, rows);
  int index = 0;
  int emitted = 0;
  char line[128];
  while (index < count) {
    if (rows[index].prio < threshold) {
      index += 1;
      continue;
    }
    format_task(&rows[index], line, sizeof(line));
    printf("%s\n", line);
    emitted += 1;
    index += 1;
  }
  printf("N %d\n", emitted);
  return 1;
}
