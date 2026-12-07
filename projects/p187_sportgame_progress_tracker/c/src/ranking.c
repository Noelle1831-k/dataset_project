#include "app.h"

#define TEXT_CAP 128

long long composite_of(const Entry *entry) {
  long long den = entry->minutes > 0 ? entry->minutes : 1;
  long long pace = (entry->score * 600) / den;
  return entry->score * 100 + entry->stat * 10 + pace;
}

int compare_entries(const void *left, const void *right) {
  const Entry *first = (const Entry *)left;
  const Entry *second = (const Entry *)right;
  long long first_comp = composite_of(first);
  long long second_comp = composite_of(second);
  if (first_comp != second_comp) {
    return first_comp > second_comp ? -1 : 1;
  }
  if (first->minutes != second->minutes) {
    return first->minutes < second->minutes ? -1 : 1;
  }
  if (first->sid != second->sid) {
    return first->sid < second->sid ? -1 : 1;
  }
  return 0;
}

int rank_command(Tracker *tracker, char **tok, LineList *out) {
  if (!parse_word(tok[1], "ERR SPORT", 12, 0)) {
    return 0;
  }
  const char *game = NULL;
  int has_game = 0;
  long long rank_k = 0;
  if (tok[3] != NULL) {
    if (!parse_word(tok[2], "ERR GAME", 12, 1)) {
      return 0;
    }
    game = tok[2];
    has_game = 1;
    if (!parse_bounded(tok[3], RANK_MIN, RANK_MAX, &rank_k)) {
      return 0;
    }
  } else {
    if (!parse_bounded(tok[2], RANK_MIN, RANK_MAX, &rank_k)) {
      return 0;
    }
  }

  size_t count = 0;
  Entry *candidates = collect_matches(tracker, tok[1], game, has_game, &count);
  if (count > 0 && candidates == NULL) {
    return 0;
  }
  if (count > 1) {
    qsort(candidates, count, sizeof(Entry), compare_entries);
  }
  long long available = (long long)count;
  long long shown = rank_k > available ? available : rank_k;
  const char *label = has_game ? game : "*";

  char text[TEXT_CAP];
  snprintf(text, sizeof(text), "RANK %s %s k=%lld n=%lld",
           tok[1], label, rank_k, shown);
  if (!lines_push(out, text)) {
    free(candidates);
    set_error("ERR FULL");
    return 0;
  }

  long long pos = 0;
  while (pos < shown) {
    const Entry *entry = &candidates[pos];
    snprintf(text, sizeof(text), "%lld %lld %s %lld",
             pos + 1, entry->sid, entry->game, composite_of(entry));
    if (!lines_push(out, text)) {
      free(candidates);
      set_error("ERR FULL");
      return 0;
    }
    pos += 1;
  }
  free(candidates);
  return 1;
}
