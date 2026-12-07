#include "common.h"

static int sort_key = 0;
static int sort_desc = 0;

static int64_t row_key(const Territory *territory) {
  if (sort_key == 1) return territory->value;
  if (sort_key == 2) return territory->defense;
  return territory->tid;
}

static int cmp_filter(const void *left, const void *right) {
  const Territory *a = (const Territory *)left;
  const Territory *b = (const Territory *)right;
  int64_t ka = row_key(a);
  int64_t kb = row_key(b);
  if (ka != kb) {
    if (sort_desc) return ka > kb ? -1 : 1;
    return ka < kb ? -1 : 1;
  }
  return a->tid < b->tid ? -1 : (a->tid > b->tid ? 1 : 0);
}

static int cmp_value(const void *left, const void *right) {
  const Territory *a = (const Territory *)left;
  const Territory *b = (const Territory *)right;
  if (a->value != b->value) return a->value > b->value ? -1 : 1;
  return a->tid < b->tid ? -1 : (a->tid > b->tid ? 1 : 0);
}

StatusCode srch_filter(const Registry *registry, const FieldMap *fields,
                       Territory *rows, int *count) {
  const char *terrains[] = {"any", "plain", "forest", "hill", "mountain"};
  const char *owners[] = {"any", "neutral", "empire", "enemy"};
  const char *sorts[] = {"id", "value", "defense"};
  const char *orders[] = {"asc", "desc"};
  char terrain[16], owner[16], sorter[16], order[16];
  int64_t min_value = 0, max_defense = 0, top = 0;
  StatusCode status = lex_enum(fields, "terrain", "any", terrains, 5, terrain);
  if (status != ST_OK) return status;
  status = lex_enum(fields, "owner", "any", owners, 4, owner);
  if (status != ST_OK) return status;
  status = lex_int(fields, "min_value", 0, 0, 10000, &min_value);
  if (status != ST_OK) return status;
  status = lex_int(fields, "max_defense", 10000, 0, 10000, &max_defense);
  if (status != ST_OK) return status;
  status = lex_enum(fields, "sort", "id", sorts, 3, sorter);
  if (status != ST_OK) return status;
  status = lex_enum(fields, "order", "asc", orders, 2, order);
  if (status != ST_OK) return status;
  status = lex_int(fields, "top", 0, 0, MAX_REGIONS, &top);
  if (status != ST_OK) return status;
  Territory all[MAX_REGIONS];
  int total = reg_all(registry, all);
  int selected = 0;
  for (int i = 0; i < total; ++i) {
    if (strcmp(terrain, "any") != 0 && strcmp(all[i].terrain, terrain) != 0) continue;
    if (strcmp(owner, "any") != 0 && strcmp(dom_owner_name(all[i].owner), owner) != 0) continue;
    if (all[i].value < min_value || all[i].defense > max_defense) continue;
    rows[selected++] = all[i];
  }
  sort_key = strcmp(sorter, "value") == 0 ? 1 : (strcmp(sorter, "defense") == 0 ? 2 : 0);
  sort_desc = strcmp(order, "desc") == 0;
  qsort(rows, (size_t)selected, sizeof(Territory), cmp_filter);
  if (top > 0 && selected > (int)top) selected = (int)top;
  *count = selected;
  return ST_OK;
}

int srch_leaderboard(const Registry *registry, int limit, Territory *rows) {
  int count = reg_owned(registry, rows);
  qsort(rows, (size_t)count, sizeof(Territory), cmp_value);
  if (limit >= 0 && count > limit) count = limit;
  return count;
}

void srch_render(const Territory *rows, int count, LineBuffer *out) {
  char line[LINE_LEN];
  snprintf(line, sizeof(line), "FILTER COUNT=%d", count);
  lb_add(out, line);
  int64_t total_value = 0, total_defense = 0;
  for (int i = 0; i < count; ++i) {
    dom_token(&rows[i], line, sizeof(line));
    lb_add(out, line);
    total_value += rows[i].value;
    total_defense += rows[i].defense;
  }
  snprintf(line, sizeof(line), "TOTAL VALUE=%" PRId64 " DEFENSE=%" PRId64,
           total_value, total_defense);
  lb_add(out, line);
}
