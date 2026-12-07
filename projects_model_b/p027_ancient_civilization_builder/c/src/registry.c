#include "common.h"

void reg_init(Registry *reg) {
  reg->count = 0;
}

int reg_find(const Registry *reg, const char *id) {
  for (int i = 0; i < reg->count; i++) {
    if (strcmp(reg->items[i].id, id) == 0) {
      return i;
    }
  }
  return -1;
}

bool reg_has(const Registry *reg, const char *id) {
  return reg_find(reg, id) >= 0;
}

Structure *reg_get(Registry *reg, const char *id, StatusCode *status) {
  int index = reg_find(reg, id);
  if (index < 0) {
    *status = ST_NOT_FOUND;
    return NULL;
  }
  *status = ST_OK;
  return &reg->items[index];
}

StatusCode reg_add(Registry *reg, const Structure *st) {
  if (reg->count >= MAX_STRUCTURES) {
    return ST_RANGE;
  }
  int pos = 0;
  while (pos < reg->count && strcmp(reg->items[pos].id, st->id) < 0) {
    pos++;
  }
  for (int i = reg->count; i > pos; i--) {
    reg->items[i] = reg->items[i - 1];
  }
  reg->items[pos] = *st;
  reg->count++;
  return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id) {
  int index = reg_find(reg, id);
  if (index < 0) {
    return ST_NOT_FOUND;
  }
  for (int i = index; i < reg->count - 1; i++) {
    reg->items[i] = reg->items[i + 1];
  }
  reg->count--;
  return ST_OK;
}

int reg_count(const Registry *reg) {
  return reg->count;
}

int reg_levels(const Registry *reg, const char *type) {
  int total = 0;
  for (int i = 0; i < reg->count; i++) {
    if (strcmp(reg->items[i].type, type) == 0) {
      total += reg->items[i].level;
    }
  }
  return total;
}

int reg_type_count(const Registry *reg, const char *type) {
  int total = 0;
  for (int i = 0; i < reg->count; i++) {
    if (strcmp(reg->items[i].type, type) == 0) {
      total++;
    }
  }
  return total;
}

void reg_replace(Registry *reg, const Structure *items, int n) {
  reg->count = 0;
  for (int i = 0; i < n && i < MAX_STRUCTURES; i++) {
    reg->items[i] = items[i];
    reg->count++;
  }
}
