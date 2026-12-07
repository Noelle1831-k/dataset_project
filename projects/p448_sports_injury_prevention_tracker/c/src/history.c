#include "app.h"

void history_init(History *hist) {
  hist->count = 0;
}

void history_push(History *hist, const HistoryEntry *entry) {
  if (hist->count >= MAX_HISTORY) {
    memmove(&hist->entries[0], &hist->entries[1],
            sizeof(HistoryEntry) * (size_t)(MAX_HISTORY - 1));
    hist->count = MAX_HISTORY - 1;
  }
  hist->entries[hist->count] = *entry;
  hist->count += 1;
}

bool history_pop(History *hist, HistoryEntry *out) {
  if (hist->count == 0) {
    return false;
  }
  hist->count -= 1;
  *out = hist->entries[hist->count];
  return true;
}

void history_clear(History *hist) {
  hist->count = 0;
}

void undo(Store *state, History *hist) {
  HistoryEntry entry;
  if (!history_pop(hist, &entry)) {
    printf("ERR NOHIST\n");
    return;
  }
  if (strcmp(entry.kind, "ATHLETE") == 0) {
    remove_athlete(state, entry.id);
  } else if (strcmp(entry.kind, "EXERCISE") == 0) {
    remove_exercise(state, entry.id);
  } else if (strcmp(entry.kind, "INJURY") == 0) {
    remove_injury(state, entry.id);
  } else if (strcmp(entry.kind, "PROGRESS") == 0) {
    Injury *found = get_injury(state, entry.id);
    if (found != NULL) {
      found->recovery = entry.prev1;
    }
  } else if (strcmp(entry.kind, "ROUTINE") == 0) {
    Athlete *athlete = get_athlete(state, entry.id);
    if (athlete != NULL) {
      athlete->plan_secs = entry.prev1;
      athlete->plan_value = entry.prev2;
    }
  }
  printf("OK UNDO %s\n", entry.kind);
}
