#include "app.h"

static int matches(const Entry *entry, const char *sport, const char *game,
                   int has_game) {
  if (strcmp(entry->sport, sport) != 0) {
    return 0;
  }
  if (has_game && strcmp(entry->game, game) != 0) {
    return 0;
  }
  return 1;
}

size_t count_matches(Tracker *tracker, const char *sport, const char *game,
                     int has_game) {
  size_t found = 0;
  size_t idx = 0;
  while (idx < tracker->count) {
    if (matches(&tracker->items[idx], sport, game, has_game)) {
      found += 1;
    }
    idx += 1;
  }
  return found;
}

Entry *collect_matches(Tracker *tracker, const char *sport, const char *game,
                       int has_game, size_t *count) {
  size_t found = count_matches(tracker, sport, game, has_game);
  *count = 0;
  if (found == 0) {
    return NULL;
  }
  Entry *out = (Entry *)malloc(found * sizeof(Entry));
  if (out == NULL) {
    set_error("ERR FULL");
    return NULL;
  }
  size_t pos = 0;
  size_t idx = 0;
  while (idx < tracker->count) {
    if (matches(&tracker->items[idx], sport, game, has_game)) {
      out[pos] = tracker->items[idx];
      pos += 1;
    }
    idx += 1;
  }
  *count = pos;
  return out;
}
