#include "common.h"

static const char *const FILTER_KEYS[] = {
    "kind", "layer", "tint", "min_area", "max_area", "min_w", "max_w", "sort", "limit"};
static int sort_mode = 0;

static int compare_shapes(const void *left_ptr, const void *right_ptr) {
  const Shape *left = *(const Shape **)left_ptr;
  const Shape *right = *(const Shape **)right_ptr;
  if (sort_mode == 1) {
    i64 left_area = dom_area(left);
    i64 right_area = dom_area(right);
    if (left_area != right_area) return left_area > right_area ? -1 : 1;
  } else if (sort_mode == 2) {
    if (left->layer != right->layer) return left->layer > right->layer ? -1 : 1;
  }
  return strcmp(left->id, right->id);
}

typedef struct {
  char kind[8];
  int has_kind;
  char tint[8];
  int has_tint;
  i64 layer;
  int has_layer;
  i64 min_area;
  int has_min_area;
  i64 max_area;
  int has_max_area;
  i64 min_w;
  int has_min_w;
  i64 max_w;
  int has_max_w;
  char order[8];
  int has_order;
  i64 limit;
  int has_limit;
} FilterArgs;

static StatusCode parse_filter(const ArgMap *args, FilterArgs *filter) {
  StatusCode status;
  memset(filter, 0, sizeof(*filter));
  status = lex_ensure_keys(args, FILTER_KEYS, 9);
  if (status != ST_OK) return status;
  status = lex_enum_opt(args, "kind", KIND_NAMES, KIND_COUNT,
                        filter->kind, sizeof(filter->kind), &filter->has_kind);
  if (status != ST_OK) return status;
  status = lex_enum_opt(args, "tint", TINT_NAMES, TINT_COUNT,
                        filter->tint, sizeof(filter->tint), &filter->has_tint);
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "layer", 0, 9, &filter->layer, &filter->has_layer);
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "min_area", 0, 100000000,
                       &filter->min_area, &filter->has_min_area);
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "max_area", 0, 100000000,
                       &filter->max_area, &filter->has_max_area);
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "min_w", 1, 10000, &filter->min_w, &filter->has_min_w);
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "max_w", 1, 10000, &filter->max_w, &filter->has_max_w);
  if (status != ST_OK) return status;
  status = lex_enum_opt(args, "sort", SORT_NAMES, SORT_COUNT,
                        filter->order, sizeof(filter->order), &filter->has_order);
  if (status != ST_OK) return status;
  if (filter->has_order == 0) snprintf(filter->order, sizeof(filter->order), "%s", "id");
  status = lex_int_opt(args, "limit", 1, 1000, &filter->limit, &filter->has_limit);
  if (status != ST_OK) return status;
  if (filter->has_min_area && filter->has_max_area && filter->min_area > filter->max_area) {
    return lex_fail(ST_BAD_ARG, "RANGE");
  }
  if (filter->has_min_w && filter->has_max_w && filter->min_w > filter->max_w) {
    return lex_fail(ST_BAD_ARG, "RANGE");
  }
  return ST_OK;
}

static int accepts(const Shape *shape, const FilterArgs *filter) {
  i64 area = dom_area(shape);
  if (filter->has_kind && strcmp(shape->kind, filter->kind) != 0) return 0;
  if (filter->has_tint && strcmp(shape->tint, filter->tint) != 0) return 0;
  if (filter->has_layer && shape->layer != filter->layer) return 0;
  if (filter->has_min_area && area < filter->min_area) return 0;
  if (filter->has_max_area && area > filter->max_area) return 0;
  if (filter->has_min_w && shape->w < filter->min_w) return 0;
  if (filter->has_max_w && shape->w > filter->max_w) return 0;
  return 1;
}

StatusCode srch_filter(const Registry *registry, const ArgMap *args, Text *out) {
  FilterArgs filter;
  const Shape **chosen;
  int count = 0;
  int index;
  StatusCode status = parse_filter(args, &filter);
  if (status != ST_OK) return status;
  chosen = (const Shape **)malloc((size_t)registry->count * sizeof(const Shape *));
  if (chosen == NULL && registry->count > 0) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  for (index = 0; index < registry->count; ++index) {
    if (accepts(&registry->items[index], &filter)) chosen[count++] = &registry->items[index];
  }
  if (strcmp(filter.order, "area") == 0) sort_mode = 1;
  else if (strcmp(filter.order, "layer") == 0) sort_mode = 2;
  else sort_mode = 0;
  if (count > 1) qsort(chosen, (size_t)count, sizeof(const Shape *), compare_shapes);
  if (filter.has_limit && filter.limit < count) count = (int)filter.limit;
  txt_appendf(out, "OK FILTER count=%d ids=", count);
  if (count == 0) txt_append(out, "-");
  for (index = 0; index < count; ++index) {
    if (index > 0) txt_append(out, ",");
    txt_append(out, chosen[index]->id);
  }
  free(chosen);
  return ST_OK;
}
