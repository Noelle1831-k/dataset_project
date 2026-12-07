#include "app.hpp"

const int kActLimit = 1000000;
const int kEstLimit = 1000000;

static string err_line(const string &code) {
  return "ERR " + code;
}

string cmd_add(const vector<string> &toks) {
  if (toks.size() != 6) {
    return err_line("ARG");
  }
  const string &tid = toks[1];
  const string &project = toks[2];
  if (!valid_id(tid) || !valid_project(project)) {
    return err_line("ARG");
  }
  int pri = 0;
  if (!parse_range(toks[3], 1, 5, pri)) {
    return err_line("RANGE");
  }
  int est = 0;
  if (!parse_range(toks[4], 0, kEstLimit, est)) {
    return err_line("RANGE");
  }
  const string &assignee = toks[5];
  if (!valid_assignee(assignee)) {
    return err_line("ARG");
  }
  if (find_index(tid) >= 0) {
    return err_line("DUP");
  }
  Task rec;
  rec.id = tid;
  rec.project = project;
  rec.pri = pri;
  rec.est = est;
  rec.act = 0;
  rec.revs = 0;
  rec.status = "TODO";
  rec.assignee = assignee;
  if (!insert_task(rec)) {
    return err_line("CAP");
  }
  record_action("ADD", nullptr, tid);
  return "OK ADD " + tid;
}

string cmd_set(const vector<string> &toks) {
  if (toks.size() != 3) {
    return err_line("ARG");
  }
  const string &tid = toks[1];
  const string &status = toks[2];
  if (!valid_id(tid) || !valid_status(status)) {
    return err_line("ARG");
  }
  Task *task = find_task(tid);
  if (task == nullptr) {
    return err_line("NOTFOUND");
  }
  string cur = task->status;
  bool forward = (cur == "TODO" && status == "DOING") || (cur == "DOING" && status == "DONE");
  if (!forward) {
    return err_line("STATE");
  }
  record_action("SET", task, tid);
  task->status = status;
  task->revs += 1;
  return "OK SET " + tid + " " + status;
}

string cmd_assign(const vector<string> &toks) {
  if (toks.size() != 3) {
    return err_line("ARG");
  }
  const string &tid = toks[1];
  const string &who = toks[2];
  if (!valid_id(tid) || !valid_assignee(who)) {
    return err_line("ARG");
  }
  Task *task = find_task(tid);
  if (task == nullptr) {
    return err_line("NOTFOUND");
  }
  if (task->assignee == who) {
    return err_line("STATE");
  }
  record_action("ASSIGN", task, tid);
  task->assignee = who;
  task->revs += 1;
  return "OK ASSIGN " + tid + " " + who;
}

string cmd_log(const vector<string> &toks) {
  if (toks.size() != 3) {
    return err_line("ARG");
  }
  const string &tid = toks[1];
  if (!valid_id(tid)) {
    return err_line("ARG");
  }
  int ms = 0;
  if (!parse_range(toks[2], 1, kActLimit, ms)) {
    return err_line("RANGE");
  }
  Task *task = find_task(tid);
  if (task == nullptr) {
    return err_line("NOTFOUND");
  }
  if (task->status == "TODO") {
    return err_line("STATE");
  }
  long long next = static_cast<long long>(task->act) + ms;
  if (next > kActLimit) {
    return err_line("RANGE");
  }
  record_action("LOG", task, tid);
  task->act = static_cast<int>(next);
  return "OK LOG " + tid + " " + to_string(task->act);
}

string cmd_del(const vector<string> &toks) {
  if (toks.size() != 2) {
    return err_line("ARG");
  }
  const string &tid = toks[1];
  if (!valid_id(tid)) {
    return err_line("ARG");
  }
  Task *task = find_task(tid);
  if (task == nullptr) {
    return err_line("NOTFOUND");
  }
  record_action("DEL", task, tid);
  remove_by_id(tid);
  return "OK DEL " + tid + " " + to_string(total_tasks());
}

string cmd_undo(const vector<string> &toks) {
  if (toks.size() > 2) {
    return err_line("ARG");
  }
  int n = 1;
  if (toks.size() == 2) {
    if (!parse_range(toks[1], 1, 1000, n)) {
      return err_line("RANGE");
    }
  }
  int applied = 0;
  int remaining = 0;
  if (!undo_actions(n, applied, remaining)) {
    return err_line("EMPTY");
  }
  return "OK UNDO " + to_string(applied) + " " + to_string(remaining);
}
