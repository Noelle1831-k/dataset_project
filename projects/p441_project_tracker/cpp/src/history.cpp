#include "app.hpp"

void reset_history() {
  g_hist.clear();
}

int history_depth() {
  return static_cast<int>(g_hist.size());
}

string peek_kind() {
  if (g_hist.empty()) {
    return "";
  }
  return g_hist.back().kind;
}

void record_action(const string &kind, const Task *snap, const string &tid) {
  UndoEntry entry;
  entry.kind = kind;
  entry.id = tid;
  entry.has_snap = snap != nullptr;
  if (snap != nullptr) {
    entry.snap = *snap;
  }
  g_hist.push_back(entry);
}

bool undo_actions(int n, int &applied, int &remaining) {
  int total = static_cast<int>(g_hist.size());
  if (n < 1 || n > total) {
    return false;
  }
  applied = 0;
  while (applied < n) {
    UndoEntry entry = g_hist.back();
    g_hist.pop_back();
    if (entry.kind == "ADD") {
      remove_by_id(entry.id);
    } else if (entry.kind == "DEL") {
      if (!restore_task(entry.snap)) {
        return false;
      }
    } else {
      int idx = find_index(entry.id);
      if (idx < 0) {
        return false;
      }
      if (!replace_at(idx, entry.snap)) {
        return false;
      }
    }
    applied += 1;
  }
  remaining = static_cast<int>(g_hist.size());
  return true;
}
