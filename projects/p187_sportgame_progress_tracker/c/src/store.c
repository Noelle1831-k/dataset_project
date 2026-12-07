#include "app.h"

static void free_snapshot(HistRecord *record) {
  if (record->snap_items != NULL) {
    free(record->snap_items);
    record->snap_items = NULL;
  }
  record->snap_count = 0;
  record->has_snap = 0;
}

Tracker *new_tracker(void) {
  Tracker *tracker = (Tracker *)calloc(1, sizeof(Tracker));
  if (tracker == NULL) {
    set_error("ERR FULL");
    return NULL;
  }
  tracker->count = 0;
  tracker->hist_count = 0;
  tracker->seq = 0;
  return tracker;
}

void free_tracker(Tracker *tracker) {
  if (tracker == NULL) {
    return;
  }
  size_t idx = 0;
  while (idx < tracker->hist_count) {
    free_snapshot(&tracker->hist[idx]);
    idx += 1;
  }
  free(tracker);
}

Entry *find_entry(Tracker *tracker, long long sid) {
  size_t idx = 0;
  while (idx < tracker->count) {
    if (tracker->items[idx].sid == sid) {
      return &tracker->items[idx];
    }
    idx += 1;
  }
  return NULL;
}

int is_full(const Tracker *tracker) {
  return tracker->count >= MAX_ENTRIES;
}

int put_entry(Tracker *tracker, const Entry *entry) {
  Entry *existing = find_entry(tracker, entry->sid);
  if (existing != NULL) {
    *existing = *entry;
    return 1;
  }
  if (tracker->count >= MAX_ENTRIES) {
    set_error("ERR FULL");
    return 0;
  }
  tracker->items[tracker->count] = *entry;
  tracker->count += 1;
  return 1;
}

void drop_entry(Tracker *tracker, long long sid) {
  size_t idx = 0;
  while (idx < tracker->count) {
    if (tracker->items[idx].sid == sid) {
      size_t tail = tracker->count - idx - 1;
      if (tail > 0) {
        memmove(&tracker->items[idx], &tracker->items[idx + 1],
                tail * sizeof(Entry));
      }
      tracker->count -= 1;
      return;
    }
    idx += 1;
  }
}

void clear_tracker(Tracker *tracker) {
  size_t idx = 0;
  while (idx < tracker->hist_count) {
    free_snapshot(&tracker->hist[idx]);
    idx += 1;
  }
  tracker->count = 0;
  tracker->hist_count = 0;
  tracker->seq = 0;
}

long long next_seq(Tracker *tracker) {
  tracker->seq += 1;
  return tracker->seq;
}

void push_history(Tracker *tracker, HistRecord *record) {
  if (tracker->hist_count >= MAX_HISTORY) {
    free_snapshot(&tracker->hist[0]);
    memmove(&tracker->hist[0], &tracker->hist[1],
            (MAX_HISTORY - 1) * sizeof(HistRecord));
    tracker->hist_count -= 1;
  }
  tracker->hist[tracker->hist_count] = *record;
  tracker->hist_count += 1;
}

void lines_init(LineList *list) {
  list->items = NULL;
  list->count = 0;
  list->cap = 0;
}

int lines_push(LineList *list, const char *text) {
  if (list->count >= list->cap) {
    size_t next_cap = list->cap == 0 ? 8 : list->cap * 2;
    char **grown = (char **)realloc(list->items, next_cap * sizeof(char *));
    if (grown == NULL) {
      return 0;
    }
    list->items = grown;
    list->cap = next_cap;
  }
  size_t len = strlen(text);
  char *copy = (char *)malloc(len + 1);
  if (copy == NULL) {
    return 0;
  }
  memcpy(copy, text, len + 1);
  list->items[list->count] = copy;
  list->count += 1;
  return 1;
}

void lines_free(LineList *list) {
  size_t idx = 0;
  while (idx < list->count) {
    free(list->items[idx]);
    idx += 1;
  }
  free(list->items);
  list->items = NULL;
  list->count = 0;
  list->cap = 0;
}
