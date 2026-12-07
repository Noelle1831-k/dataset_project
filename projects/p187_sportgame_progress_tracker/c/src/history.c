#include "app.h"

#define TEXT_CAP 96

int undo_last(Tracker *tracker, LineList *out) {
  if (tracker->hist_count == 0) {
    set_error("ERR UNDO");
    return 0;
  }
  size_t slot = tracker->hist_count - 1;
  HistRecord record = tracker->hist[slot];
  tracker->hist_count = slot;
  memset(&tracker->hist[slot], 0, sizeof(HistRecord));

  if (strcmp(record.kind, "ADD") == 0) {
    drop_entry(tracker, record.sid);
  } else if (strcmp(record.kind, "DEL") == 0) {
    if (record.has_old) {
      put_entry(tracker, &record.old_entry);
    }
  } else if (strcmp(record.kind, "UPD") == 0) {
    if (record.has_old) {
      put_entry(tracker, &record.old_entry);
    }
  } else if (strcmp(record.kind, "INIT") == 0) {
    if (record.has_snap) {
      tracker->count = 0;
      size_t idx = 0;
      while (idx < record.snap_count) {
        tracker->items[idx] = record.snap_items[idx];
        idx += 1;
      }
      tracker->count = record.snap_count;
      free(record.snap_items);
    }
  } else {
    set_error("ERR UNDO");
    return 0;
  }

  char text[TEXT_CAP];
  snprintf(text, sizeof(text), "OK UNDO %s %lld", record.kind, record.sid);
  if (!lines_push(out, text)) {
    set_error("ERR FULL");
    return 0;
  }
  return 1;
}

size_t history_depth(const Tracker *tracker) {
  return tracker->hist_count;
}

int can_undo(const Tracker *tracker) {
  return tracker->hist_count > 0;
}
