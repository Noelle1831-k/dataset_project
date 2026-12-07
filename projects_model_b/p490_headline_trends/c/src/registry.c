#include "common.h"

void reg_init(Registry *reg) {
  reg->n = 0;
  reg->total_registered = 0;
  reg->total_removed = 0;
}

int reg_count(const Registry *reg) {
  return reg->n;
}

const Article *reg_find_const(const Registry *reg, const char *hid) {
  for (int i = 0; i < reg->n; i += 1) {
    if (strcmp(reg->items[i].hid, hid) == 0) return &reg->items[i];
  }
  return NULL;
}

Article *reg_find(Registry *reg, const char *hid) {
  for (int i = 0; i < reg->n; i += 1) {
    if (strcmp(reg->items[i].hid, hid) == 0) return &reg->items[i];
  }
  return NULL;
}

bool reg_contains(const Registry *reg, const char *hid) {
  return reg_find_const(reg, hid) != NULL;
}

bool reg_add(Registry *reg, const Article *a) {
  if (reg_contains(reg, a->hid)) return false;
  if (reg->n >= REG_CAP) return false;
  reg->items[reg->n] = *a;
  reg->n += 1;
  reg->total_registered += 1;
  return true;
}

void reg_force_add(Registry *reg, const Article *a) {
  if (reg->n >= REG_CAP) return;
  reg->items[reg->n] = *a;
  reg->n += 1;
  reg->total_registered += 1;
}

bool reg_remove(Registry *reg, const char *hid) {
  for (int i = 0; i < reg->n; i += 1) {
    if (strcmp(reg->items[i].hid, hid) != 0) continue;
    for (int j = i + 1; j < reg->n; j += 1) {
      reg->items[j - 1] = reg->items[j];
    }
    reg->n -= 1;
    reg->total_removed += 1;
    return true;
  }
  return false;
}

int reg_collect(const Registry *reg, const char *cat, bool use_filter, Article *out, int cap) {
  int written = 0;
  for (int i = 0; i < reg->n && written < cap; i += 1) {
    if (use_filter && strcmp(reg->items[i].cat, cat) != 0) continue;
    out[written] = reg->items[i];
    written += 1;
  }
  return written;
}

int64_t reg_heat_total(const Article *pool, int n) {
  int64_t total = 0;
  for (int i = 0; i < n; i += 1) {
    total += dom_heat(&pool[i]);
  }
  return total;
}

int64_t reg_read_total(const Registry *reg) {
  int64_t total = 0;
  for (int i = 0; i < reg->n; i += 1) {
    total += reg->items[i].reads;
  }
  return total;
}
