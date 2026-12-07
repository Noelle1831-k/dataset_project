#include "app.h"

static void emit_err(const char *code) {
  printf("ERR %s\n", code);
}

void cmd_add(char **toks, int ntok) {
  if (ntok != 6) {
    emit_err("ARG");
    return;
  }
  if (!valid_id(toks[1]) || !valid_project(toks[2]) || !valid_assignee(toks[5])) {
    emit_err("ARG");
    return;
  }
  int pri = 0;
  int est = 0;
  if (!parse_range(toks[3], 1, 5, &pri)) {
    emit_err("RANGE");
    return;
  }
  if (!parse_range(toks[4], 0, 1000000, &est)) {
    emit_err("RANGE");
    return;
  }
  if (find_index(toks[1]) >= 0) {
    emit_err("DUP");
    return;
  }
  Task rec;
  memset(&rec, 0, sizeof(rec));
  copy_field(rec.id, FIELD_MAX, toks[1]);
  copy_field(rec.project, FIELD_MAX, toks[2]);
  copy_field(rec.assignee, FIELD_MAX, toks[5]);
  rec.pri = pri;
  rec.est = est;
  rec.act = 0;
  rec.revs = 0;
  copy_field(rec.status, STATUS_MAX, "TODO");
  if (!insert_task(&rec)) {
    emit_err("CAP");
    return;
  }
  record_action("ADD", NULL, toks[1]);
  printf("OK ADD %s\n", toks[1]);
}

void cmd_set(char **toks, int ntok) {
  if (ntok != 3) {
    emit_err("ARG");
    return;
  }
  if (!valid_id(toks[1]) || !valid_status(toks[2])) {
    emit_err("ARG");
    return;
  }
  Task *task = find_task(toks[1]);
  if (task == NULL) {
    emit_err("NOTFOUND");
    return;
  }
  bool forward = false;
  if (strcmp(task->status, "TODO") == 0 && strcmp(toks[2], "DOING") == 0) {
    forward = true;
  } else if (strcmp(task->status, "DOING") == 0 && strcmp(toks[2], "DONE") == 0) {
    forward = true;
  }
  if (!forward) {
    emit_err("STATE");
    return;
  }
  record_action("SET", task, toks[1]);
  copy_field(task->status, STATUS_MAX, toks[2]);
  task->revs += 1;
  printf("OK SET %s %s\n", toks[1], toks[2]);
}

void cmd_assign(char **toks, int ntok) {
  if (ntok != 3) {
    emit_err("ARG");
    return;
  }
  if (!valid_id(toks[1]) || !valid_assignee(toks[2])) {
    emit_err("ARG");
    return;
  }
  Task *task = find_task(toks[1]);
  if (task == NULL) {
    emit_err("NOTFOUND");
    return;
  }
  if (strcmp(task->assignee, toks[2]) == 0) {
    emit_err("STATE");
    return;
  }
  record_action("ASSIGN", task, toks[1]);
  copy_field(task->assignee, FIELD_MAX, toks[2]);
  task->revs += 1;
  printf("OK ASSIGN %s %s\n", toks[1], toks[2]);
}

void cmd_log(char **toks, int ntok) {
  if (ntok != 3) {
    emit_err("ARG");
    return;
  }
  if (!valid_id(toks[1])) {
    emit_err("ARG");
    return;
  }
  int ms = 0;
  if (!parse_range(toks[2], 1, 1000000, &ms)) {
    emit_err("RANGE");
    return;
  }
  Task *task = find_task(toks[1]);
  if (task == NULL) {
    emit_err("NOTFOUND");
    return;
  }
  if (strcmp(task->status, "TODO") == 0) {
    emit_err("STATE");
    return;
  }
  long long next = (long long)task->act + (long long)ms;
  if (next > 1000000LL) {
    emit_err("RANGE");
    return;
  }
  record_action("LOG", task, toks[1]);
  task->act = (int)next;
  printf("OK LOG %s %lld\n", toks[1], next);
}

void cmd_del(char **toks, int ntok) {
  if (ntok != 2) {
    emit_err("ARG");
    return;
  }
  if (!valid_id(toks[1])) {
    emit_err("ARG");
    return;
  }
  Task *task = find_task(toks[1]);
  if (task == NULL) {
    emit_err("NOTFOUND");
    return;
  }
  record_action("DEL", task, toks[1]);
  remove_by_id(toks[1]);
  printf("OK DEL %s %d\n", toks[1], total_tasks());
}

void cmd_undo(char **toks, int ntok) {
  if (ntok > 2) {
    emit_err("ARG");
    return;
  }
  int n = 1;
  if (ntok == 2) {
    if (!parse_range(toks[1], 1, 1000, &n)) {
      emit_err("RANGE");
      return;
    }
  }
  if (!undo_actions(n)) {
    emit_err("EMPTY");
    return;
  }
  printf("OK UNDO %d %d\n", n, history_depth());
}
