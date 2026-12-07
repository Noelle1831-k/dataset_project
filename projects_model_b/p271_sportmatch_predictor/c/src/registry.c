#include "common.h"

StatusCode reg_init(Registry *reg, int capacity) {
  if (capacity < 1) {
    return ST_BAD_ARG;
  }
  reg->items = (Match *)malloc(sizeof(Match) * (size_t)capacity);
  if (reg->items == NULL) {
    reg->count = 0;
    reg->capacity = 0;
    return ST_EMPTY;
  }
  reg->count = 0;
  reg->capacity = capacity;
  return ST_OK;
}

void reg_free(Registry *reg) {
  free(reg->items);
  reg->items = NULL;
  reg->count = 0;
  reg->capacity = 0;
}

bool reg_add(Registry *reg, const Match *match) {
  for (int i = 0; i < reg->count; ++i) {
    if (strcmp(reg->items[i].mid, match->mid) == 0) {
      return false;
    }
  }
  if (reg->count >= reg->capacity) {
    if (reg->capacity >= MAX_MATCHES) {
      return false;
    }
    int grown = reg->capacity * 2;
    if (grown > MAX_MATCHES) {
      grown = MAX_MATCHES;
    }
    Match *items = (Match *)realloc(reg->items, sizeof(Match) * (size_t)grown);
    if (items == NULL) {
      return false;
    }
    reg->items = items;
    reg->capacity = grown;
  }
  reg->items[reg->count] = *match;
  reg->count += 1;
  return true;
}

Match *reg_find(Registry *reg, const char *mid) {
  for (int i = 0; i < reg->count; ++i) {
    if (strcmp(reg->items[i].mid, mid) == 0) {
      return &reg->items[i];
    }
  }
  return NULL;
}

int reg_count(const Registry *reg) {
  return reg->count;
}

Counts reg_counts(const Registry *reg) {
  Counts summary = {0, 0, 0};

  for (int i = 0; i < reg->count; ++i) {
    if (reg->items[i].status == MATCH_PENDING) {
      summary.pending += 1;
    } else if (reg->items[i].status == MATCH_PREDICTED) {
      summary.predicted += 1;
    } else {
      summary.resolved += 1;
    }
  }
  return summary;
}

bool reg_snapshot(const Registry *reg, Registry *snap) {
  snap->count = reg->count;
  snap->capacity = reg->count > 0 ? reg->count : 1;
  snap->items = (Match *)malloc(sizeof(Match) * (size_t)snap->capacity);
  if (snap->items == NULL) {
    snap->count = 0;
    return false;
  }
  if (reg->count > 0) {
    memcpy(snap->items, reg->items, sizeof(Match) * (size_t)reg->count);
  }
  return true;
}

bool reg_restore(Registry *reg, const Registry *snap) {
  if (reg->capacity < snap->count) {
    Match *items = (Match *)realloc(reg->items, sizeof(Match) * (size_t)snap->count);
    if (items == NULL) {
      return false;
    }
    reg->items = items;
    reg->capacity = snap->count;
  }
  if (snap->count > 0) {
    memcpy(reg->items, snap->items, sizeof(Match) * (size_t)snap->count);
  }
  reg->count = snap->count;
  return true;
}
