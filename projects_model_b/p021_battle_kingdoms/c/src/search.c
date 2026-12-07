#include "common.h"

typedef struct {
  const Kingdom *kingdom;
  int64_t value;
} Row;

int64_t srch_metric(const Kingdom *k, const char *key) {
  if (strcmp(key, "POWER") == 0) return dom_power(k);
  if (strcmp(key, "TROOPS") == 0) return dom_troops(k);
  if (strcmp(key, "WALLS") == 0) return k->walls;
  if (strcmp(key, "RAIDS") == 0) return k->raids_won;
  if (strcmp(key, "GOLD") == 0) return k->gold;
  if (strcmp(key, "WOOD") == 0) return k->wood;
  return k->stone;
}

int srch_matches(int64_t value, const char *op, int64_t target) {
  if (strcmp(op, "LT") == 0) return value < target;
  if (strcmp(op, "LE") == 0) return value <= target;
  if (strcmp(op, "EQ") == 0) return value == target;
  if (strcmp(op, "GE") == 0) return value >= target;
  return value > target;
}

static int compare_rows(const void *left, const void *right) {
  const Row *a = (const Row *)left;
  const Row *b = (const Row *)right;
  if (a->value != b->value) return a->value > b->value ? -1 : 1;
  return strcmp(a->kingdom->name, b->kingdom->name);
}

int64_t srch_metric(const Kingdom *k, const char *key);

int srch_filter(const Kingdom *kingdoms, int n, const Tokens *args, char ***lines, int *count) {
  static const char *const KEYS[7] = {"POWER", "GOLD", "WOOD", "STONE", "TROOPS", "WALLS", "RAIDS"};
  static const char *const OPS[5] = {"LT", "LE", "EQ", "GE", "GT"};
  char key[16], op[16];
  int64_t target;
  if (lex_choice(args->items[0], KEYS, 7, key) != ST_OK) { lex_set_error("KEY"); return ST_BAD_ARG; }
  if (lex_choice(args->items[1], OPS, 5, op) != ST_OK) { lex_set_error("OP"); return ST_BAD_ARG; }
  if (lex_int(args->items[2], 0, BK_RESOURCE_CAP, &target) != ST_OK) return ST_BAD_ARG;
  Row *rows = (Row *)calloc((size_t)n, sizeof(Row));
  if (rows == NULL) return ST_INTERNAL;
  int found = 0;
  for (int index = 0; index < n; index++) {
    int64_t value = srch_metric(&kingdoms[index], key);
    if (srch_matches(value, op, target)) {
      rows[found].kingdom = &kingdoms[index];
      rows[found].value = value;
      found++;
    }
  }
  qsort(rows, (size_t)found, sizeof(Row), compare_rows);
  *lines = (char **)calloc((size_t)found + 1, sizeof(char *));
  for (int index = 0; index < found; index++) {
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "ROW %s %s=%" PRId64, rows[index].kingdom->name, key, rows[index].value);
    (*lines)[*count] = (char *)malloc(strlen(buffer) + 1);
    strcpy((*lines)[*count], buffer);
    (*count)++;
  }
  char ending[128];
  snprintf(ending, sizeof(ending), "END FILTER count=%d key=%s op=%s value=%" PRId64, found, key, op, target);
  (*lines)[*count] = (char *)malloc(strlen(ending) + 1);
  strcpy((*lines)[*count], ending);
  (*count)++;
  free(rows);
  return ST_OK;
}

int srch_compare_value(const void *left, const void *right) {
  const Kingdom *a = (const Kingdom *)left;
  const Kingdom *b = (const Kingdom *)right;
  int64_t left_power = dom_power(a), right_power = dom_power(b);
  if (left_power != right_power) return left_power > right_power ? -1 : 1;
  return strcmp(a->name, b->name);
}

void srch_sort_rank(Kingdom *kingdoms, int n) {
  qsort(kingdoms, (size_t)n, sizeof(Kingdom), srch_compare_value);
}

int srch_leaderboard(const Kingdom *kingdoms, int n, int64_t limit, char ***lines, int *count) {
  Kingdom sorted[BK_MAX_KINGDOMS];
  for (int index = 0; index < n; index++) sorted[index] = kingdoms[index];
  srch_sort_rank(sorted, n);
  int taken = n < (int)limit ? n : (int)limit;
  *lines = (char **)calloc((size_t)taken + 1, sizeof(char *));
  for (int index = 0; index < taken; index++) {
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "RANK %d %s power=%" PRId64 " troops=%" PRId64,
             index + 1, sorted[index].name, dom_power(&sorted[index]), dom_troops(&sorted[index]));
    (*lines)[*count] = (char *)malloc(strlen(buffer) + 1);
    strcpy((*lines)[*count], buffer);
    (*count)++;
  }
  char ending[64];
  snprintf(ending, sizeof(ending), "END LEADERBOARD count=%d", taken);
  (*lines)[*count] = (char *)malloc(strlen(ending) + 1);
  strcpy((*lines)[*count], ending);
  (*count)++;
  return ST_OK;
}
