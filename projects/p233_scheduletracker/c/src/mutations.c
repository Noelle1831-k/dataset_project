#include "app.h"

int add_task(Store *store, History *history, char **args, int argc,
             char *out, size_t out_size) {
  if (argc != 6) {
    set_error("E_ARG");
    return 0;
  }
  if (!valid_id(args[0])) {
    set_error("E_ARG");
    return 0;
  }
  if (!valid_title(args[1])) {
    set_error("E_ARG");
    return 0;
  }
  if (store_find(store, args[0]) != NULL) {
    set_error("E_DUP");
    return 0;
  }
  int ok = 0;
  long long day = parse_integer(args[2], &ok);
  if (!ok || !check_day(day)) {
    return 0;
  }
  long long start = parse_integer(args[3], &ok);
  if (!ok) {
    return 0;
  }
  long long dur = parse_integer(args[4], &ok);
  if (!ok || !check_span(start, dur)) {
    return 0;
  }
  long long prio = parse_integer(args[5], &ok);
  if (!ok || !check_prio(prio)) {
    return 0;
  }
  Task task;
  snprintf(task.id, sizeof(task.id), "%s", args[0]);
  snprintf(task.title, sizeof(task.title), "%s", args[1]);
  task.day = day;
  task.start = start;
  task.dur = dur;
  task.prio = prio;
  task.done = 0;
  if (!store_add(store, &task)) {
    return 0;
  }
  history_record(history, "del", &task);
  snprintf(out, out_size, "OK ADD %s", task.id);
  return 1;
}

int update_task(Store *store, History *history, char **args, int argc,
                char *out, size_t out_size) {
  if (argc != 3) {
    set_error("E_ARG");
    return 0;
  }
  if (!valid_id(args[0])) {
    set_error("E_ARG");
    return 0;
  }
  Task *task = store_find(store, args[0]);
  if (task == NULL) {
    set_error("E_ID");
    return 0;
  }
  char field[MAX_TITLE + 1];
  upper_copy(args[1], field);
  Task edited = *task;
  int ok = 0;
  if (strcmp(field, "TITLE") == 0) {
    if (!valid_title(args[2])) {
      set_error("E_ARG");
      return 0;
    }
    snprintf(edited.title, sizeof(edited.title), "%s", args[2]);
  } else if (strcmp(field, "STATUS") == 0) {
    edited.done = parse_status(args[2], &ok);
    if (!ok) {
      return 0;
    }
  } else {
    long long value = parse_integer(args[2], &ok);
    if (!ok) {
      return 0;
    }
    if (strcmp(field, "DAY") == 0) {
      if (!check_day(value)) {
        return 0;
      }
      edited.day = value;
    } else if (strcmp(field, "START") == 0) {
      edited.start = value;
    } else if (strcmp(field, "DUR") == 0) {
      edited.dur = value;
    } else if (strcmp(field, "PRIO") == 0) {
      if (!check_prio(value)) {
        return 0;
      }
      edited.prio = value;
    } else {
      set_error("E_ARG");
      return 0;
    }
    if (!check_span(edited.start, edited.dur)) {
      return 0;
    }
  }
  history_record(history, "restore", task);
  *task = edited;
  snprintf(out, out_size, "OK UPDATE %s %s", edited.id, field);
  return 1;
}

int delete_task(Store *store, History *history, char **args, int argc,
                char *out, size_t out_size) {
  if (argc != 1) {
    set_error("E_ARG");
    return 0;
  }
  if (!valid_id(args[0])) {
    set_error("E_ARG");
    return 0;
  }
  Task *task = store_find(store, args[0]);
  if (task == NULL) {
    set_error("E_ID");
    return 0;
  }
  history_record(history, "restore", task);
  if (!store_remove(store, task->id)) {
    set_error("E_ID");
    return 0;
  }
  snprintf(out, out_size, "OK DEL %s", args[0]);
  return 1;
}
