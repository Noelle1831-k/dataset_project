#include "common.h"

static bool reg_grow(Registry *reg, int need) {
  DomClass *grown;
  int cap;
  if (need <= reg->cap) {
    return true;
  }
  cap = reg->cap == 0 ? 8 : reg->cap;
  while (cap < need) {
    cap *= 2;
  }
  grown = (DomClass *)realloc(reg->items, (size_t)cap * sizeof(DomClass));
  if (grown == NULL) {
    return false;
  }
  reg->items = grown;
  reg->cap = cap;
  return true;
}

void reg_init(Registry *reg) {
  memset(reg, 0, sizeof *reg);
}

void reg_free(Registry *reg) {
  free(reg->items);
  reg->items = NULL;
  reg->count = 0;
  reg->cap = 0;
}

int reg_count(const Registry *reg) {
  return reg->count;
}

DomClass *reg_find(Registry *reg, const char *cid) {
  int i;
  for (i = 0; i < reg->count; ++i) {
    if (strcmp(reg->items[i].id, cid) == 0) {
      return &reg->items[i];
    }
  }
  return NULL;
}

bool reg_insert(Registry *reg, const DomClass *item) {
  if (reg->count >= MAX_CLASSES || reg_find(reg, item->id) != NULL) {
    return false;
  }
  if (!reg_grow(reg, reg->count + 1)) {
    return false;
  }
  reg->items[reg->count] = *item;
  reg->count += 1;
  return true;
}

bool reg_remove(Registry *reg, const char *cid, DomClass *out) {
  int found = -1;
  int i;
  for (i = 0; i < reg->count; ++i) {
    if (strcmp(reg->items[i].id, cid) == 0) {
      found = i;
      break;
    }
  }
  if (found < 0) {
    return false;
  }
  *out = reg->items[found];
  for (i = found; i + 1 < reg->count; ++i) {
    reg->items[i] = reg->items[i + 1];
  }
  reg->count -= 1;
  return true;
}

static int reg_cmp_id(const void *left, const void *right) {
  const DomClass *a = (const DomClass *)left;
  const DomClass *b = (const DomClass *)right;
  return strcmp(a->id, b->id);
}

int reg_ordered(const Registry *reg, DomClass *out, int cap) {
  int n = reg->count < cap ? reg->count : cap;
  if (n > 0) {
    memcpy(out, reg->items, (size_t)n * sizeof(DomClass));
  }
  qsort(out, (size_t)n, sizeof(DomClass), reg_cmp_id);
  return n;
}

int reg_snapshot(const Registry *reg, DomClass *out, int cap) {
  int n = reg->count < cap ? reg->count : cap;
  if (n > 0) {
    memcpy(out, reg->items, (size_t)n * sizeof(DomClass));
  }
  return n;
}

void reg_restore(Registry *reg, const DomClass *snap, int count) {
  int i;
  reg->count = 0;
  for (i = 0; i < count; ++i) {
    if (!reg_grow(reg, reg->count + 1)) {
      return;
    }
    reg->items[reg->count] = snap[i];
    reg->count += 1;
  }
}
