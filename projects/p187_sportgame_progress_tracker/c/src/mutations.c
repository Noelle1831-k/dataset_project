#include "app.h"

#define TEXT_CAP 128

static void init_record(HistRecord *record, const char *kind, long long sid) {
  memset(record, 0, sizeof(HistRecord));
  size_t len = strlen(kind);
  if (len >= sizeof(record->kind)) {
    len = sizeof(record->kind) - 1;
  }
  memcpy(record->kind, kind, len);
  record->kind[len] = '\0';
  record->sid = sid;
}

int add_entry(Tracker *tracker, char **tok, LineList *out) {
  long long sid = 0;
  long long score = 0;
  long long minutes = 0;
  long long stat = 0;
  if (!parse_bounded(tok[1], ID_MIN, ID_MAX, &sid)) {
    return 0;
  }
  if (!parse_word(tok[2], "ERR SPORT", 12, 0)) {
    return 0;
  }
  if (!parse_word(tok[3], "ERR GAME", 12, 1)) {
    return 0;
  }
  if (!parse_bounded(tok[4], SCORE_MIN, SCORE_MAX, &score)) {
    return 0;
  }
  if (!parse_bounded(tok[5], MINUTES_MIN, MINUTES_MAX, &minutes)) {
    return 0;
  }
  if (!parse_bounded(tok[6], STAT_MIN, STAT_MAX, &stat)) {
    return 0;
  }
  if (find_entry(tracker, sid) != NULL) {
    set_error("ERR DUP");
    return 0;
  }
  if (is_full(tracker)) {
    set_error("ERR FULL");
    return 0;
  }

  Entry entry;
  memset(&entry, 0, sizeof(entry));
  entry.sid = sid;
  memcpy(entry.sport, tok[2], strlen(tok[2]) + 1);
  memcpy(entry.game, tok[3], strlen(tok[3]) + 1);
  entry.score = score;
  entry.minutes = minutes;
  entry.stat = stat;
  entry.seq = next_seq(tracker);
  if (!put_entry(tracker, &entry)) {
    return 0;
  }

  HistRecord record;
  init_record(&record, "ADD", sid);
  push_history(tracker, &record);
  char text[TEXT_CAP];
  snprintf(text, sizeof(text), "OK ADD %lld %lld", sid, composite_of(&entry));
  if (!lines_push(out, text)) {
    set_error("ERR FULL");
    return 0;
  }
  return 1;
}

int update_entry(Tracker *tracker, char **tok, LineList *out) {
  long long sid = 0;
  long long score = 0;
  long long minutes = 0;
  long long stat = 0;
  if (!parse_bounded(tok[1], ID_MIN, ID_MAX, &sid)) {
    return 0;
  }
  if (!parse_bounded(tok[2], SCORE_MIN, SCORE_MAX, &score)) {
    return 0;
  }
  if (!parse_bounded(tok[3], MINUTES_MIN, MINUTES_MAX, &minutes)) {
    return 0;
  }
  if (!parse_bounded(tok[4], STAT_MIN, STAT_MAX, &stat)) {
    return 0;
  }

  Entry *entry = find_entry(tracker, sid);
  if (entry == NULL) {
    set_error("ERR NOTFOUND");
    return 0;
  }

  HistRecord record;
  init_record(&record, "UPD", sid);
  record.has_old = 1;
  record.old_entry = *entry;
  entry->score = score;
  entry->minutes = minutes;
  entry->stat = stat;
  push_history(tracker, &record);

  char text[TEXT_CAP];
  snprintf(text, sizeof(text), "OK UPD %lld %lld", sid, composite_of(entry));
  if (!lines_push(out, text)) {
    set_error("ERR FULL");
    return 0;
  }
  return 1;
}

int delete_entry(Tracker *tracker, char **tok, LineList *out) {
  long long sid = 0;
  if (!parse_bounded(tok[1], ID_MIN, ID_MAX, &sid)) {
    return 0;
  }
  Entry *entry = find_entry(tracker, sid);
  if (entry == NULL) {
    set_error("ERR NOTFOUND");
    return 0;
  }

  HistRecord record;
  init_record(&record, "DEL", sid);
  record.has_old = 1;
  record.old_entry = *entry;
  drop_entry(tracker, sid);
  push_history(tracker, &record);

  char text[TEXT_CAP];
  snprintf(text, sizeof(text), "OK DEL %lld", sid);
  if (!lines_push(out, text)) {
    set_error("ERR FULL");
    return 0;
  }
  return 1;
}

int reset_all(Tracker *tracker, LineList *out) {
  size_t count = tracker->count;
  Entry *snap = NULL;
  if (count > 0) {
    snap = (Entry *)malloc(count * sizeof(Entry));
    if (snap == NULL) {
      set_error("ERR FULL");
      return 0;
    }
    memcpy(snap, tracker->items, count * sizeof(Entry));
  }
  clear_tracker(tracker);

  HistRecord record;
  init_record(&record, "INIT", 0);
  record.has_snap = 1;
  record.snap_items = snap;
  record.snap_count = count;
  push_history(tracker, &record);

  if (!lines_push(out, "OK INIT")) {
    set_error("ERR FULL");
    return 0;
  }
  return 1;
}
