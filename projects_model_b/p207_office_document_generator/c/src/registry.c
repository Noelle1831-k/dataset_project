#include "common.h"

static int reg_index(const Registry *reg, const char *id) {
  int index = 0;
  for (index = 0; index < reg->count; index++) {
    if (strcmp(reg->docs[index].id, id) == 0) {
      return index;
    }
  }
  return -1;
}

static int reg_cmp_id(const void *left, const void *right) {
  const Document *a = (const Document *)left;
  const Document *b = (const Document *)right;
  return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
  reg->count = 0;
  reg->version = 0;
}

bool reg_has(const Registry *reg, const char *id) {
  return reg_index(reg, id) >= 0;
}

const Document *reg_get(const Registry *reg, const char *id) {
  int index = reg_index(reg, id);
  if (index < 0) {
    return NULL;
  }
  return &reg->docs[index];
}

StatusCode reg_put(Registry *reg, const Document *doc) {
  int index = reg_index(reg, doc->id);
  if (index >= 0) {
    reg->docs[index] = *doc;
    return ST_OK;
  }
  if (reg->count >= REG_MAX_DOCS) {
    return ST_EMPTY;
  }
  reg->docs[reg->count] = *doc;
  reg->count++;
  return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id) {
  int index = reg_index(reg, id);
  if (index < 0) {
    return ST_NOT_FOUND;
  }
  if (index + 1 < reg->count) {
    memmove(&reg->docs[index], &reg->docs[index + 1],
            sizeof(Document) * (size_t)(reg->count - index - 1));
  }
  reg->count--;
  return ST_OK;
}

int reg_sorted_ids(const Registry *reg, Document *out) {
  if (reg->count > 0) {
    memcpy(out, reg->docs, sizeof(Document) * (size_t)reg->count);
  }
  qsort(out, (size_t)reg->count, sizeof(Document), reg_cmp_id);
  return reg->count;
}

int64_t reg_bump(Registry *reg) {
  reg->version += 1;
  return reg->version;
}
