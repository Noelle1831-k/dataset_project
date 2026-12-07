#include "common.h"

static const char *const FILTER_KEYS[6] = {"cat", "minheat", "sent", "sentv", "order", "limit"};
static const char *const BOARD_KEYS[2] = {"k", "cat"};
static const char *g_sort_order = "heat";

static void srch_error(Out *out, StatusCode code) {
  out_add(out, "ERR %s", dom_status_code(code));
}

static bool srch_key_allowed(const char *key, const char *const *allowed, int count) {
  for (int i = 0; i < count; i += 1) {
    if (strcmp(allowed[i], key) == 0) return true;
  }
  return false;
}

static bool srch_unknown_key(const FieldMap *fields, const char *const *allowed, int count) {
  for (int i = 0; i < fields->n; i += 1) {
    if (!srch_key_allowed(fields->items[i].key, allowed, count)) return true;
  }
  return false;
}

static int cmp_article(const void *left, const void *right) {
  const Article *a = (const Article *)left;
  const Article *b = (const Article *)right;
  if (strcmp(g_sort_order, "id") == 0) return strcmp(a->hid, b->hid);
  if (strcmp(g_sort_order, "reads") == 0) {
    if (a->reads != b->reads) return a->reads > b->reads ? -1 : 1;
    int64_t ha = dom_heat(a);
    int64_t hb = dom_heat(b);
    if (ha != hb) return ha > hb ? -1 : 1;
    return strcmp(a->hid, b->hid);
  }
  if (strcmp(g_sort_order, "sent") == 0) {
    if (a->sent != b->sent) return a->sent > b->sent ? -1 : 1;
    if (a->reads != b->reads) return a->reads > b->reads ? -1 : 1;
    return strcmp(a->hid, b->hid);
  }
  int64_t ha = dom_heat(a);
  int64_t hb = dom_heat(b);
  if (ha != hb) return ha > hb ? -1 : 1;
  if (a->reads != b->reads) return a->reads > b->reads ? -1 : 1;
  return strcmp(a->hid, b->hid);
}

void srch_sort(Article *pool, int n, const char *order) {
  g_sort_order = dom_order_known(order) ? order : "heat";
  qsort(pool, (size_t)n, sizeof(Article), cmp_article);
}

static bool srch_matches_sent(int64_t value, const char *op, int64_t target) {
  if (strcmp(op, "lt") == 0) return value < target;
  if (strcmp(op, "le") == 0) return value <= target;
  if (strcmp(op, "eq") == 0) return value == target;
  if (strcmp(op, "ne") == 0) return value != target;
  if (strcmp(op, "ge") == 0) return value >= target;
  return value > target;
}

void srch_filter(const Registry *reg, const FieldMap *fields, Out *out) {
  if (srch_unknown_key(fields, FILTER_KEYS, 6)) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  char cat[MAX_CAT];
  bool use_cat = fld_has(fields, "cat");
  if (use_cat && lex_category(fld_get(fields, "cat"), cat, sizeof(cat)) != ST_OK) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  int64_t minheat = 0;
  if (fld_has(fields, "minheat") &&
      lex_bounded(fld_get(fields, "minheat"), 0, 1000000000, &minheat) != ST_OK) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  char order[MAX_VAL] = "heat";
  if (fld_has(fields, "order") &&
      lex_choice(fld_get(fields, "order"), ORDER_LIST, 4, order, sizeof(order)) != ST_OK) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  int64_t limit = 0;
  if (fld_has(fields, "limit") &&
      lex_bounded(fld_get(fields, "limit"), 0, 200, &limit) != ST_OK) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  bool use_sent = fld_has(fields, "sent");
  char op[MAX_VAL] = "eq";
  int64_t target = 0;
  if (use_sent) {
    if (lex_choice(fld_get(fields, "sent"), SENT_OP_LIST, 6, op, sizeof(op)) != ST_OK) {
      srch_error(out, ST_BAD_ARG);
      return;
    }
    if (!fld_has(fields, "sentv")) {
      srch_error(out, ST_SYNTAX);
      return;
    }
    if (lex_bounded(fld_get(fields, "sentv"), -100, 100, &target) != ST_OK) {
      srch_error(out, ST_BAD_ARG);
      return;
    }
  } else if (fld_has(fields, "sentv")) {
    srch_error(out, ST_SYNTAX);
    return;
  }
  Article pool[REG_CAP];
  int n = reg_collect(reg, cat, use_cat, pool, REG_CAP);
  int kept = 0;
  for (int i = 0; i < n; i += 1) {
    const Article *a = &pool[i];
    if (use_cat && strcmp(a->cat, cat) != 0) continue;
    if (dom_heat(a) < minheat) continue;
    if (use_sent && !srch_matches_sent(a->sent, op, target)) continue;
    pool[kept] = *a;
    kept += 1;
  }
  srch_sort(pool, kept, order);
  int emitted = kept;
  if (limit > 0 && (int64_t)emitted > limit) emitted = (int)limit;
  out_add(out, "MARK %d", emitted);
  for (int i = 0; i < emitted; i += 1) {
    char row[MAX_LINE_LEN];
    dom_row(&pool[i], row, sizeof(row));
    out_add(out, "ROW %s", row);
  }
}

void srch_leaderboard(const Registry *reg, const FieldMap *fields, Out *out) {
  if (srch_unknown_key(fields, BOARD_KEYS, 2)) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  int64_t k = 10;
  if (fld_has(fields, "k") && lex_bounded(fld_get(fields, "k"), 1, 50, &k) != ST_OK) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  char cat[MAX_CAT];
  bool use_cat = fld_has(fields, "cat");
  if (use_cat && lex_category(fld_get(fields, "cat"), cat, sizeof(cat)) != ST_OK) {
    srch_error(out, ST_BAD_ARG);
    return;
  }
  Article pool[REG_CAP];
  int n = reg_collect(reg, cat, use_cat, pool, REG_CAP);
  srch_sort(pool, n, "heat");
  int emitted = n;
  if ((int64_t)emitted > k) emitted = (int)k;
  out_add(out, "BOARD %d", emitted);
  for (int i = 0; i < emitted; i += 1) {
    out_add(out, "TOP %d %s %" PRId64 " %" PRId64, i + 1, pool[i].hid, dom_heat(&pool[i]),
            pool[i].reads);
  }
}
