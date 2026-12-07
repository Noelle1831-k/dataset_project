#include "common.h"

static StatusCode reg_reserve(Registry *registry, int needed) {
  Shape *grown;
  int capacity;
  if (needed <= registry->cap) return ST_OK;
  capacity = registry->cap > 0 ? registry->cap * 2 : 8;
  while (capacity < needed) capacity *= 2;
  grown = (Shape *)realloc(registry->items, (size_t)capacity * sizeof(Shape));
  if (grown == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  registry->items = grown;
  registry->cap = capacity;
  return ST_OK;
}

int reg_count(const Registry *registry) { return registry->count; }

const Shape *reg_find(const Registry *registry, const char *id) {
  int index;
  for (index = 0; index < registry->count; ++index) {
    if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
  }
  return NULL;
}

StatusCode reg_add(Registry *registry, const Shape *shape) {
  StatusCode status;
  if (reg_find(registry, shape->id) != NULL) return lex_fail(ST_BAD_ARG, "DUP_ID");
  status = reg_reserve(registry, registry->count + 1);
  if (status != ST_OK) return status;
  registry->items[registry->count] = *shape;
  registry->count += 1;
  return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Shape *shape) {
  int index;
  for (index = 0; index < registry->count; ++index) {
    if (strcmp(registry->items[index].id, shape->id) == 0) {
      registry->items[index] = *shape;
      return ST_OK;
    }
  }
  return lex_fail(ST_BAD_ARG, "NOT_FOUND");
}

StatusCode reg_remove(Registry *registry, const char *id) {
  int index;
  for (index = 0; index < registry->count; ++index) {
    if (strcmp(registry->items[index].id, id) == 0) {
      if (index + 1 < registry->count) {
        memmove(&registry->items[index], &registry->items[index + 1],
                (size_t)(registry->count - index - 1) * sizeof(Shape));
      }
      registry->count -= 1;
      return ST_OK;
    }
  }
  return lex_fail(ST_BAD_ARG, "NOT_FOUND");
}

StatusCode reg_copy(const Registry *registry, Shape **out, int *count) {
  Shape *copy;
  *out = NULL;
  *count = registry->count;
  if (registry->count == 0) return ST_OK;
  copy = (Shape *)malloc((size_t)registry->count * sizeof(Shape));
  if (copy == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  memcpy(copy, registry->items, (size_t)registry->count * sizeof(Shape));
  *out = copy;
  return ST_OK;
}

StatusCode reg_restore(Registry *registry, const Shape *items, int count) {
  Shape *copy = NULL;
  if (count > 0) {
    copy = (Shape *)malloc((size_t)count * sizeof(Shape));
    if (copy == NULL) return lex_fail(ST_BAD_ARG, "BAD_ARG");
    memcpy(copy, items, (size_t)count * sizeof(Shape));
  }
  free(registry->items);
  registry->items = copy;
  registry->count = count;
  registry->cap = count;
  return ST_OK;
}

void reg_free(Registry *registry) {
  free(registry->items);
  registry->items = NULL;
  registry->count = 0;
  registry->cap = 0;
}
