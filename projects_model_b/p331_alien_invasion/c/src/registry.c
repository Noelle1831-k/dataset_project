#include "common.h"

void reg_reset(Registry *reg) {
  memset(reg, 0, sizeof(*reg));
  reg->next_id = 1;
}

Alien *reg_add(Registry *reg, char sector, const char *type, int64_t power, int difficulty) {
  if (reg->count >= MAX_CONTACTS) return NULL;
  Alien alien = dom_build(reg->next_id, sector, type, power, difficulty);
  reg->next_id++;
  reg->items[reg->count] = alien;
  return &reg->items[reg->count++];
}

Alien *reg_find(Registry *reg, int id) {
  for (int i = 0; i < reg->count; i++) if (reg->items[i].id == id) return &reg->items[i];
  return NULL;
}

int reg_active_count(Registry *reg) {
  int count = 0;
  for (int i = 0; i < reg->count; i++) if (strcmp(reg->items[i].status, "active") == 0) count++;
  return count;
}

int64_t reg_active_power(Registry *reg) {
  int64_t total = 0;
  for (int i = 0; i < reg->count; i++) {
    if (strcmp(reg->items[i].status, "active") == 0) total += reg->items[i].power;
  }
  return total;
}

void reg_sector_counts(Registry *reg, int counts[26]) {
  memset(counts, 0, 26 * sizeof(int));
  for (int i = 0; i < reg->count; i++) {
    if (strcmp(reg->items[i].status, "active") == 0) counts[reg->items[i].sector - 'A']++;
  }
}
