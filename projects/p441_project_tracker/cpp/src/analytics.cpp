#include "app.hpp"

long long median_estimate(vector<Task *> rows) {
  if (rows.empty()) {
    return 0;
  }
  vector<int> values;
  size_t i = 0;
  while (i < rows.size()) {
    values.push_back(rows[i]->est);
    i += 1;
  }
  sort(values.begin(), values.end());
  size_t n = values.size();
  size_t mid = n / 2;
  if (n % 2 == 1) {
    return values[mid];
  }
  return (static_cast<long long>(values[mid - 1]) + values[mid]) / 2;
}

Stats summarize(const string &project) {
  vector<Task *> rows = select_tasks(project, "", false, 0, false);
  Stats s;
  s.n = static_cast<long long>(rows.size());
  s.done = 0;
  s.est = 0;
  s.act = 0;
  s.avgpri = 0;
  s.medest = 0;
  s.over = 0;
  s.effbp = 0;
  long long pri = 0;
  size_t i = 0;
  while (i < rows.size()) {
    Task &task = *rows[i];
    if (task.status == "DONE") {
      s.done += 1;
    }
    s.est += task.est;
    s.act += task.act;
    pri += task.pri;
    if (task.act > task.est) {
      s.over += 1;
    }
    i += 1;
  }
  s.open = s.n - s.done;
  if (s.n > 0) {
    s.avgpri = pri / s.n;
  }
  if (s.est > 0) {
    s.effbp = (s.act * 10000) / s.est;
  }
  s.medest = median_estimate(rows);
  return s;
}

string format_stats(const string &project, const Stats &s) {
  string out = "STATS " + project;
  out += " n=" + to_string(s.n);
  out += " done=" + to_string(s.done);
  out += " open=" + to_string(s.open);
  out += " est=" + to_string(s.est);
  out += " act=" + to_string(s.act);
  out += " avgpri=" + to_string(s.avgpri);
  out += " medest=" + to_string(s.medest);
  out += " over=" + to_string(s.over);
  out += " effbp=" + to_string(s.effbp);
  return out;
}

string cmd_stats(const vector<string> &toks) {
  if (toks.size() != 2) {
    return "ERR ARG";
  }
  const string &project = toks[1];
  if (!valid_project(project)) {
    return "ERR ARG";
  }
  if (!project_exists(project)) {
    return "ERR NOTFOUND";
  }
  Stats s = summarize(project);
  return format_stats(project, s);
}
