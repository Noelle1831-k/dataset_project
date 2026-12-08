#include "common.h"

void reg_init(Registry *reg) {
  memset(reg, 0, sizeof(*reg));
}

bool reg_has(const Registry *reg, const char *id) {
  for (int i = 0; i < reg->count; ++i) {
    if (strcmp(reg->items[i].id, id) == 0) {
      return true;
    }
  }
  return false;
}

Entity *reg_get(Registry *reg, const char *id) {
  for (int i = 0; i < reg->count; ++i) {
    if (strcmp(reg->items[i].id, id) == 0) {
      return &reg->items[i];
    }
  }
  return NULL;
}

StatusCode reg_add(Registry *reg, const Entity *entity) {
  if (reg->count >= REG_MAX_ENTITIES) {
    return ST_BAD_ARG;
  }
  reg->items[reg->count] = *entity;
  reg->count += 1;
  reg->registered += 1;
  return ST_OK;
}

void reg_note_auto(Registry *reg) {
  reg->auto_blocks += 1;
}

void reg_snapshot(const Registry *reg, Entity *rows, int *count) {
  if (reg->count > 0) {
    memcpy(rows, reg->items, (size_t)reg->count * sizeof(Entity));
  }
  *count = reg->count;
}

void reg_restore(Registry *reg, const Entity *rows, int count) {
  if (count > 0) {
    memcpy(reg->items, rows, (size_t)count * sizeof(Entity));
  }
  reg->count = count;
}
