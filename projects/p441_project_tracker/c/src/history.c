#include "app.h"

void reset_history(void) {
  g_hist_count = 0;
}

int history_depth(void) {
  return g_hist_count;
}

void record_action(const char *kind, const Task *snap, const char *tid) {
  if (g_hist_count >= HIST_CAP) {
    return;
  }
  UndoEntry *entry = &g_hist[g_hist_count];
  copy_field(entry->kind, 8, kind);
  copy_field(entry->id, FIELD_MAX, tid);
  entry->has_snap = snap != NULL;
  if (snap != NULL) {
    entry->snap = *snap;
  }
  g_hist_count += 1;
}

static bool apply_entry(const UndoEntry *entry) {
  if (strcmp(entry->kind, "ADD") == 0) {
    return remove_by_id(entry->id);
  }
  if (strcmp(entry->kind, "DEL") == 0) {
    return restore_task(&entry->snap);
  }
  int idx = find_index(entry->id);
  if (idx < 0) {
    return false;
  }
  return replace_at(idx, &entry->snap);
}

bool undo_actions(int n) {
  if (n < 1 || n > g_hist_count) {
    return false;
  }
  int left = n;
  while (left > 0) {
    UndoEntry entry = g_hist[g_hist_count - 1];
    g_hist_count -= 1;
    if (!apply_entry(&entry)) {
      return false;
    }
    left -= 1;
  }
  return true;
}
