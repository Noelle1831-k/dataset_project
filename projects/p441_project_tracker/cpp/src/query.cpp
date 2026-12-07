#include "app.hpp"

bool matches(const Task &task, const string &project, const string &status_filter, bool has_status, int minpri, bool has_minpri) {
  if (task.project != project) {
    return false;
  }
  if (has_status && task.status != status_filter) {
    return false;
  }
  if (has_minpri && task.pri < minpri) {
    return false;
  }
  return true;
}

vector<Task *> select_tasks(const string &project, const string &status_filter, bool has_status, int minpri, bool has_minpri) {
  vector<Task *> rows;
  size_t idx = 0;
  while (idx < g_tasks.size()) {
    Task &task = g_tasks[idx];
    if (matches(task, project, status_filter, has_status, minpri, has_minpri)) {
      rows.push_back(&task);
    }
    idx += 1;
  }
  sort(rows.begin(), rows.end(), [](Task *a, Task *b) {
    return a->id < b->id;
  });
  return rows;
}

string format_row(const Task &task) {
  string line = "ROW " + task.id + " " + task.project + " " + to_string(task.pri) + " " + to_string(task.est);
  line += " " + to_string(task.act) + " " + task.status + " " + task.assignee + " " + to_string(task.revs);
  return line;
}

string cmd_list(const vector<string> &toks) {
  if (toks.size() < 2 || toks.size() > 4) {
    return "ERR ARG";
  }
  const string &project = toks[1];
  if (!valid_project(project)) {
    return "ERR ARG";
  }
  string status_filter;
  bool has_status = false;
  int minpri = 0;
  bool has_minpri = false;
  if (toks.size() >= 3) {
    if (!valid_status(toks[2])) {
      return "ERR ARG";
    }
    status_filter = toks[2];
    has_status = true;
  }
  if (toks.size() == 4) {
    if (!parse_range(toks[3], 1, 5, minpri)) {
      return "ERR ARG";
    }
    has_minpri = true;
  }
  if (!project_exists(project)) {
    return "ERR NOTFOUND";
  }
  vector<Task *> rows = select_tasks(project, status_filter, has_status, minpri, has_minpri);
  string out;
  size_t i = 0;
  while (i < rows.size()) {
    if (i > 0) {
      out += "\n";
    }
    out += format_row(*rows[i]);
    i += 1;
  }
  if (!out.empty()) {
    out += "\n";
  }
  out += "END " + to_string(rows.size());
  return out;
}
