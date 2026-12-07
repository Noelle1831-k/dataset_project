#include "common.h"

void reg_init(Registry *reg) {
  memset(reg, 0, sizeof(*reg));
}

int reg_size(const Registry *reg) {
  return reg->count;
}

Kingdom *reg_find(Registry *reg, const char *name) {
  for (int index = 0; index < reg->count; index++) {
    if (strcmp(reg->items[index].name, name) == 0) {
      return &reg->items[index];
    }
  }
  return NULL;
}

const Kingdom *reg_find_const(const Registry *reg, const char *name) {
  for (int index = 0; index < reg->count; index++) {
    if (strcmp(reg->items[index].name, name) == 0) {
      return &reg->items[index];
    }
  }
  return NULL;
}

int reg_insert(Registry *reg, const Kingdom *kingdom) {
  if (reg->count >= BK_MAX_KINGDOMS || reg_find(reg, kingdom->name) != NULL) {
    return 0;
  }
  reg->items[reg->count] = *kingdom;
  reg->count++;
  return 1;
}

int reg_names(const Registry *reg, char names[BK_MAX_KINGDOMS][BK_NAME_LEN + 1]) {
  for (int index = 0; index < reg->count; index++) {
    snprintf(names[index], BK_NAME_LEN + 1, "%s", reg->items[index].name);
  }
  for (int left = 0; left < reg->count; left++) {
    for (int right = left + 1; right < reg->count; right++) {
      if (strcmp(names[left], names[right]) > 0) {
        char swap[BK_NAME_LEN + 1];
        strcpy(swap, names[left]);
        strcpy(names[left], names[right]);
        strcpy(names[right], swap);
      }
    }
  }
  return reg->count;
}

int reg_sorted(const Registry *reg, Kingdom out[BK_MAX_KINGDOMS]) {
  char names[BK_MAX_KINGDOMS][BK_NAME_LEN + 1];
  int count = reg_names(reg, names);
  for (int index = 0; index < count; index++) {
    const Kingdom *kingdom = reg_find_const(reg, names[index]);
    out[index] = *kingdom;
  }
  return count;
}

Totals reg_tally(const Registry *reg) {
  Totals totals;
  memset(&totals, 0, sizeof(totals));
  for (int index = 0; index < reg->count; index++) {
    const Kingdom *k = &reg->items[index];
    totals.kingdoms++;
    if (strcmp(k->status, "ACTIVE") == 0) totals.active++;
    else if (strcmp(k->status, "FALLEN") == 0) totals.fallen++;
    totals.gold += k->gold;
    totals.wood += k->wood;
    totals.stone += k->stone;
    totals.troops += dom_troops(k);
    totals.power += dom_power(k);
    totals.raids_won += k->raids_won;
    totals.raids_lost += k->raids_lost;
  }
  return totals;
}

void reg_snapshot(const Registry *reg, Snapshot *snapshot) {
  snapshot->tick = reg->tick;
  snapshot->count = reg->count;
  for (int index = 0; index < reg->count; index++) {
    snapshot->kingdoms[index] = reg->items[index];
  }
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
  reg->tick = snapshot->tick;
  reg->count = snapshot->count;
  for (int index = 0; index < snapshot->count; index++) {
    reg->items[index] = snapshot->kingdoms[index];
  }
}
