#include "common.h"

/* Transaction journal: snapshots and backwards replay. */

void jrn_init(Journal *journal) {
  /* Start with an empty replay stack. */
  journal->count = 0;
}

int jrn_depth(const Journal *journal) {
  /* Number of replayable pre-images. */
  return journal->count;
}

void jrn_record(Journal *journal, const char *id, const Filter *previous) {
  /* Push a defensive snapshot before the live record mutates. */
  JournalEntry *slot;
  if (journal->count >= MAX_JOURNAL) {
    int i;
    for (i = 1; i < journal->count; i++) {
      journal->entries[i - 1] = journal->entries[i];
    }
    journal->count--;
  }
  slot = &journal->entries[journal->count];
  snprintf(slot->id, ID_LEN, "%s", id);
  slot->had = previous != NULL;
  if (previous != NULL) {
    dom_clone(previous, &slot->previous);
  } else {
    memset(&slot->previous, 0, sizeof(Filter));
  }
  journal->count++;
}

int jrn_replay(Journal *journal, Registry *registry, int64_t steps) {
  /* Undo up to `steps` snapshots, newest first. */
  int applied = 0;
  while (applied < steps && journal->count > 0) {
    JournalEntry *entry = &journal->entries[journal->count - 1];
    Filter copy;
    dom_clone(&entry->previous, &copy);
    if (entry->had) {
      reg_restore(registry, entry->id, &copy);
    } else {
      reg_restore(registry, entry->id, NULL);
    }
    journal->count--;
    applied++;
  }
  return applied;
}
