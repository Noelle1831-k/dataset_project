#include "common.h"

void reg_clear(Registry *reg)
{
  reg->count = 0;
  reg->next_id = 1;
  memset(reg->lookup, 0, sizeof(reg->lookup));
}

Entry *reg_add(Registry *reg, int64_t value)
{
  if (reg->count >= MAX_ENTRIES || value < -9999 || value > 9999) {
    return NULL;
  }
  int64_t ident = reg->next_id;
  if (ident < 1 || ident > MAX_ENTRIES) {
    return NULL;
  }
  Entry *entry = &reg->entries[reg->count];
  entry->ident = ident;
  entry->value = value;
  reg->lookup[ident] = reg->count + 1;
  reg->count++;
  reg->next_id++;
  return entry;
}

Entry *reg_find(Registry *reg, int64_t ident)
{
  if (ident < 1 || ident > MAX_ENTRIES) {
    return NULL;
  }
  int slot = reg->lookup[ident];
  if (slot == 0 || slot > reg->count) {
    return NULL;
  }
  return &reg->entries[slot - 1];
}

int64_t reg_total(const Registry *reg)
{
  int64_t total = 0;
  for (int i = 0; i < reg->count; i++) {
    total += reg->entries[i].value;
  }
  return total;
}

int64_t reg_value_count(const Registry *reg, int64_t wanted)
{
  int64_t matched = 0;
  for (int i = 0; i < reg->count; i++) {
    if (reg->entries[i].value == wanted) {
      matched++;
    }
  }
  return matched;
}

void reg_snapshot(const Registry *reg, int64_t passes, const char *action, Snapshot *out)
{
  out->count = reg->count;
  out->next_id = reg->next_id;
  out->passes = passes;
  memcpy(out->entries, reg->entries, (size_t)reg->count * sizeof(Entry));
  snprintf(out->action, sizeof(out->action), "%s", action);
}

void reg_restore(Registry *reg, const Snapshot *snapshot)
{
  reg_clear(reg);
  for (int i = 0; i < snapshot->count; i++) {
    Entry *entry = &reg->entries[i];
    entry->ident = snapshot->entries[i].ident;
    entry->value = snapshot->entries[i].value;
    if (entry->ident >= 1 && entry->ident <= MAX_ENTRIES) {
      reg->lookup[entry->ident] = i + 1;
    }
  }
  reg->count = snapshot->count;
  reg->next_id = snapshot->next_id;
}

int reg_values(const Registry *reg, int64_t *values, int capacity)
{
  int count = reg->count < capacity ? reg->count : capacity;
  for (int i = 0; i < count; i++) {
    values[i] = reg->entries[i].value;
  }
  return count;
}
