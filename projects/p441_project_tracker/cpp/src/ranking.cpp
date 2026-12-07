#include "app.hpp"

const int kActCap = 999999;

bool rank_less(const Task *a, const Task *b) {
  if (a->pri != b->pri) {
    return a->pri > b->pri;
  }
  if (a->act != b->act) {
    return a->act > b->act;
  }
  if (a->est != b->est) {
    return a->est < b->est;
  }
  return a->id < b->id;
}

int score_of(const Task &task) {
  int act = task.act;
  if (act > kActCap) {
    act = kActCap;
  }
  return task.pri * 1000000 + act;
}

string cmd_rank(const vector<string> &toks) {
  if (toks.size() != 3) {
    return "ERR ARG";
  }
  const string &project = toks[1];
  if (!valid_project(project)) {
    return "ERR ARG";
  }
  int k = 0;
  if (!parse_range(toks[2], 1, 1000, k)) {
    return "ERR RANGE";
  }
  if (!project_exists(project)) {
    return "ERR NOTFOUND";
  }
  vector<Task *> pool;
  size_t idx = 0;
  while (idx < g_tasks.size()) {
    Task &task = g_tasks[idx];
    if (task.project == project) {
      pool.push_back(&task);
    }
    idx += 1;
  }
  sort(pool.begin(), pool.end(), rank_less);
  int total = static_cast<int>(pool.size());
  int limit = k;
  if (limit > total) {
    limit = total;
  }
  string out;
  int pos = 0;
  while (pos < limit) {
    Task *task = pool[static_cast<size_t>(pos)];
    if (pos > 0) {
      out += "\n";
    }
    out += "R" + to_string(pos + 1) + " " + task->id + " " + to_string(score_of(*task));
    pos += 1;
  }
  if (!out.empty()) {
    out += "\n";
  }
  out += "END " + to_string(total);
  return out;
}
