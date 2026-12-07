#include "common.h"

void reg_init(Registry *reg, Kingdom *realm) {
  reg->realm = realm;
}

int64_t reg_count(const Registry *reg) {
  return (int64_t)reg->realm->nstruct;
}

bool reg_full(const Registry *reg) {
  return reg->realm->nstruct >= MAX_STRUCTURES;
}

Structure *reg_add(Registry *reg, int kind) {
  Structure *item = NULL;
  if (reg_full(reg)) {
    return NULL;
  }
  item = &reg->realm->structs[reg->realm->nstruct];
  item->sid = reg->realm->next_id;
  item->kind = kind;
  item->level = 1;
  reg->realm->next_id += 1;
  reg->realm->nstruct += 1;
  return item;
}

Structure *reg_find(Registry *reg, int64_t sid) {
  int index = 0;
  for (index = 0; index < reg->realm->nstruct; ++index) {
    if (reg->realm->structs[index].sid == sid) {
      return &reg->realm->structs[index];
    }
  }
  return NULL;
}

int64_t reg_level_sum(const Registry *reg, int kind) {
  int64_t total = 0;
  int index = 0;
  for (index = 0; index < reg->realm->nstruct; ++index) {
    if (reg->realm->structs[index].kind == kind) {
      total += reg->realm->structs[index].level;
    }
  }
  return total;
}

bool reg_affordable(const Registry *reg, Cost cost) {
  return reg->realm->gold >= cost.gold && reg->realm->wood >= cost.wood &&
         reg->realm->stone >= cost.stone;
}

void reg_pay(Registry *reg, Cost cost) {
  reg->realm->gold -= cost.gold;
  reg->realm->wood -= cost.wood;
  reg->realm->stone -= cost.stone;
}
