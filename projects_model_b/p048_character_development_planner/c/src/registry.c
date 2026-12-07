#include "common.h"

static int reg_cmp_id(const void *left, const void *right)
{
  const DomCharacter *const *a = (const DomCharacter *const *)left;
  const DomCharacter *const *b = (const DomCharacter *const *)right;
  return strcmp((*a)->cid, (*b)->cid);
}

static int reg_cmp_role(const void *left, const void *right)
{
  return strcmp((const char *)left, (const char *)right);
}

void reg_init(RegRegistry *reg)
{
  reg->count = 0;
  reg->mutations = 0;
}

DomCharacter *reg_get(RegRegistry *reg, const char *cid)
{
  for (int index = 0; index < reg->count; index++) {
    if (strcmp(reg->items[index].cid, cid) == 0) {
      return &reg->items[index];
    }
  }
  return NULL;
}

const char *reg_add(RegRegistry *reg, const DomCharacter *hero)
{
  if (reg_get(reg, hero->cid) != NULL) {
    return "DUPLICATE";
  }
  if (reg->count >= REG_MAX_ITEMS) {
    return "RANGE";
  }
  reg->items[reg->count] = *hero;
  reg->count++;
  reg->mutations++;
  return NULL;
}

void reg_note(RegRegistry *reg)
{
  reg->mutations++;
}

int reg_size(const RegRegistry *reg)
{
  return reg->count;
}

int reg_order(const RegRegistry *reg, const DomCharacter **out)
{
  for (int index = 0; index < reg->count; index++) {
    out[index] = &reg->items[index];
  }
  qsort((void *)out, (size_t)reg->count, sizeof(out[0]), reg_cmp_id);
  return reg->count;
}

int reg_roles(const RegRegistry *reg, char out[][DOM_ROLE_MAX])
{
  int count = 0;
  for (int index = 0; index < reg->count; index++) {
    int seen = 0;
    for (int slot = 0; slot < count; slot++) {
      if (strcmp(out[slot], reg->items[index].role) == 0) {
        seen = 1;
        break;
      }
    }
    if (!seen && count < REG_MAX_ITEMS) {
      memcpy(out[count], reg->items[index].role, DOM_ROLE_MAX);
      count++;
    }
  }
  qsort(out, (size_t)count, DOM_ROLE_MAX, reg_cmp_role);
  return count;
}

int reg_members(const RegRegistry *reg, const char *role,
                const DomCharacter **out)
{
  const DomCharacter *ordered[REG_MAX_ITEMS];
  int total = reg_order(reg, ordered);
  int count = 0;
  for (int index = 0; index < total; index++) {
    if (strcmp(ordered[index]->role, role) == 0) {
      out[count] = ordered[index];
      count++;
    }
  }
  return count;
}
