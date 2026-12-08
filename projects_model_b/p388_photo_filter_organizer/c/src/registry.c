#include "common.h"

/* Dense indexed repository with aggregate counters. */

void reg_init(Registry *reg) {
  /* Reset the repository to its empty starting state. */
  reg->count = 0;
  reg->registrations = 0;
  reg->updates = 0;
  reg->removals = 0;
}

int reg_size(const Registry *reg) {
  /* Number of live records. */
  return reg->count;
}

int reg_find(const Registry *reg, const char *id) {
  /* Index lookup, or -1 when the identifier is unknown. */
  int i;
  for (i = 0; i < reg->count; i++) {
    if (strcmp(reg->items[i].id, id) == 0) {
      return i;
    }
  }
  return -1;
}

Filter *reg_at(Registry *reg, int index) {
  /* Bounds-checked mutable accessor used by update and inspect paths. */
  if (index < 0 || index >= reg->count) {
    return NULL;
  }
  return &reg->items[index];
}

StatusCode reg_insert(Registry *reg, const Filter *record, Err *err) {
  /* Append a new record at the end of the insertion order. */
  if (reg->count >= MAX_FILTERS) {
    *err = "REG_FULL";
    return ST_BAD_ARG;
  }
  dom_clone(record, &reg->items[reg->count]);
  reg->count++;
  reg->registrations++;
  return ST_OK;
}

bool reg_remove(Registry *reg, const char *id) {
  /* Drop a record by shifting the tail of the dense array left. */
  int index = reg_find(reg, id);
  int i;
  if (index < 0) {
    return false;
  }
  for (i = index; i + 1 < reg->count; i++) {
    dom_clone(&reg->items[i + 1], &reg->items[i]);
  }
  reg->count--;
  reg->removals++;
  return true;
}

void reg_restore(Registry *reg, const char *id, const Filter *previous) {
  /* Reinstate a snapshot, or drop the record when previous is NULL. */
  int index = reg_find(reg, id);
  if (previous == NULL) {
    if (index >= 0) {
      int i;
      for (i = index; i + 1 < reg->count; i++) {
        dom_clone(&reg->items[i + 1], &reg->items[i]);
      }
      reg->count--;
    }
    return;
  }
  if (index >= 0) {
    dom_clone(previous, &reg->items[index]);
    return;
  }
  if (reg->count < MAX_FILTERS) {
    dom_clone(previous, &reg->items[reg->count]);
    reg->count++;
  }
}

int reg_category_counts(const Registry *reg, char names[][TEXT_LEN],
                        int64_t *counts, int cap) {
  /* Category histogram ordered by name with the "-" bucket last. */
  int total = 0;
  int i;
  for (i = 0; i < reg->count; i++) {
    int found = -1;
    int j;
    for (j = 0; j < total; j++) {
      if (strcmp(names[j], reg->items[i].category[0] == '\0'
                              ? "-"
                              : reg->items[i].category) == 0) {
        found = j;
        break;
      }
    }
    if (found < 0) {
      if (total >= cap) {
        break;
      }
      snprintf(names[total], TEXT_LEN, "%s",
               reg->items[i].category[0] == '\0' ? "-" : reg->items[i].category);
      counts[total] = 0;
      found = total;
      total++;
    }
    counts[found]++;
  }
  for (i = 1; i < total; i++) {
    int j = i;
    while (j > 0) {
      int cmp;
      if (strcmp(names[j - 1], "-") == 0) {
        cmp = 1;
      } else if (strcmp(names[j], "-") == 0) {
        cmp = -1;
      } else {
        cmp = strcmp(names[j - 1], names[j]);
      }
      if (cmp <= 0) {
        break;
      }
      {
        char swap_name[TEXT_LEN];
        int64_t swap_count = counts[j - 1];
        snprintf(swap_name, TEXT_LEN, "%s", names[j - 1]);
        snprintf(names[j - 1], TEXT_LEN, "%s", names[j]);
        snprintf(names[j], TEXT_LEN, "%s", swap_name);
        counts[j - 1] = counts[j];
        counts[j] = swap_count;
      }
      j--;
    }
  }
  return total;
}

int reg_style_counts(const Registry *reg, char names[][STYLE_LEN],
                     int64_t *counts, int cap) {
  /* Style histogram emitted in fixed enum order. */
  int total = 0;
  int s;
  for (s = 0; s < STYLE_COUNT && total < cap; s++) {
    int i;
    int64_t tally = 0;
    for (i = 0; i < reg->count; i++) {
      if (strcmp(reg->items[i].style, STYLE_NAMES[s]) == 0) {
        tally++;
      }
    }
    if (tally > 0) {
      snprintf(names[total], STYLE_LEN, "%s", STYLE_NAMES[s]);
      counts[total] = tally;
      total++;
    }
  }
  return total;
}
