#include "common.h"

static const char *const FILTER_ALLOWED[] = {
  "color", "min_weight", "max_weight", "sort", "order", "limit", NULL
};
static const char *const FILTER_SORT[] = {"id", "weight"};
static const char *const FILTER_ORDER[] = {"asc", "desc"};
static const char *const FILTER_COLORS[] = {
  "blue", "green", "red", "amber", "violet", "gray"
};

static bool srch_matches(const Node *node, const char *color, int low, int high) {
  if (color != NULL && strcmp(node->color, color) != 0) {
    return false;
  }
  return node->weight >= low && node->weight <= high;
}

static bool srch_before(const Node *left, const Node *right,
                        bool by_weight, bool descending) {
  if (by_weight && left->weight != right->weight) {
    return descending ? left->weight > right->weight : left->weight < right->weight;
  }
  if (!by_weight && descending) {
    return strcmp(left->id, right->id) > 0;
  }
  return strcmp(left->id, right->id) < 0;
}

StatusCode srch_filter(const Registry *registry, const LexedLine *line) {
  StatusCode status = lex_require_args(line, FILTER_ALLOWED, (const char *[]){NULL});
  if (status != ST_OK) {
    return status;
  }
  const char *color = NULL;
  if (lex_has_arg(line, "color")) {
    color = lex_read_enum(line, "color", FILTER_COLORS, 6, NULL, &status);
    if (status != ST_OK) {
      return status;
    }
  }
  int low = lex_read_int(line, "min_weight", true, 0, 0, 100, &status);
  if (status != ST_OK) {
    return status;
  }
  int high = lex_read_int(line, "max_weight", true, 100, 0, 100, &status);
  if (status != ST_OK) {
    return status;
  }
  const char *sort_by = lex_read_enum(line, "sort", FILTER_SORT, 2, "id", &status);
  if (status != ST_OK) {
    return status;
  }
  const char *order = lex_read_enum(line, "order", FILTER_ORDER, 2, "asc", &status);
  if (status != ST_OK) {
    return status;
  }
  int limit = lex_read_int(line, "limit", true, 20, 1, 100, &status);
  if (status != ST_OK) {
    return status;
  }
  if (low > high) {
    return ST_BAD_ARG;
  }
  const Node *found[NG_MAX_NODES];
  int total = 0;
  for (int index = 0; index < registry->node_count; index++) {
    const Node *node = &registry->nodes[index];
    if (srch_matches(node, color, low, high)) {
      found[total++] = node;
    }
  }
  bool by_weight = strcmp(sort_by, "weight") == 0;
  bool descending = strcmp(order, "desc") == 0;
  for (int index = 1; index < total; index++) {
    const Node *moving = found[index];
    int slot = index - 1;
    while (slot >= 0 && srch_before(moving, found[slot], by_weight, descending)) {
      found[slot + 1] = found[slot];
      slot--;
    }
    found[slot + 1] = moving;
  }
  int shown = total < limit ? total : limit;
  printf("OK FILTER total=%d shown=%d\n", total, shown);
  for (int index = 0; index < shown; index++) {
    const Node *node = found[index];
    printf("NODE id=%s label=%s color=%s weight=%d\n",
           node->id, node->label, node->color, node->weight);
  }
  return ST_OK;
}
