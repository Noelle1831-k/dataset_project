#include "common.h"

void out_reset(Out *out) {
  out->n = 0;
}

void out_add(Out *out, const char *fmt, ...) {
  if (out->n >= MAX_LINES) return;
  va_list args;
  va_start(args, fmt);
  vsnprintf(out->lines[out->n], MAX_LINE_LEN, fmt, args);
  va_end(args);
  out->n += 1;
}

static void met_error(Out *out, StatusCode code) {
  out_add(out, "ERR %s", dom_status_code(code));
}

static int cmp_i64(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  if (a < b) return -1;
  if (a > b) return 1;
  return 0;
}

static int64_t met_median(int64_t *values, int n) {
  if (n == 0) return 0;
  qsort(values, (size_t)n, sizeof(int64_t), cmp_i64);
  int mid = n / 2;
  if (n % 2 == 1) return values[mid];
  return (values[mid - 1] + values[mid]) / 2;
}

static int64_t met_percentile(int64_t *values, int n, int64_t pct) {
  if (n == 0) return 0;
  qsort(values, (size_t)n, sizeof(int64_t), cmp_i64);
  int64_t idx = ((int64_t)n - 1) * pct / 100;
  return values[(int)idx];
}

static int64_t met_outliers(const int64_t *values, int n, int64_t mean) {
  if (mean <= 0) return 0;
  int64_t limit = 2 * mean;
  int64_t total = 0;
  for (int i = 0; i < n; i += 1) {
    if (values[i] > limit) total += 1;
  }
  return total;
}

void met_report(const Registry *reg, const FieldMap *fields, Out *out) {
  for (int i = 0; i < fields->n; i += 1) {
    if (strcmp(fields->items[i].key, "cat") != 0) {
      met_error(out, ST_BAD_ARG);
      return;
    }
  }
  char cat[MAX_CAT];
  bool use_cat = fld_has(fields, "cat");
  if (use_cat && lex_category(fld_get(fields, "cat"), cat, sizeof(cat)) != ST_OK) {
    met_error(out, ST_BAD_ARG);
    return;
  }
  Article pool[REG_CAP];
  int n = reg_collect(reg, cat, use_cat, pool, REG_CAP);
  if (n == 0) {
    out_add(out, "REPORT 0 0 0 0 0");
    return;
  }
  int64_t heats[REG_CAP];
  for (int i = 0; i < n; i += 1) {
    heats[i] = dom_heat(&pool[i]);
  }
  int64_t total = reg_heat_total(pool, n);
  int64_t mean = total / n;
  int64_t median = met_median(heats, n);
  int64_t p90 = met_percentile(heats, n, 90);
  int64_t outliers = met_outliers(heats, n, mean);
  out_add(out, "REPORT %d %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64, n, mean, median, p90,
          outliers);
}

void met_inspect(const Registry *reg, const FieldMap *fields, Out *out) {
  for (int i = 0; i < fields->n; i += 1) {
    if (strcmp(fields->items[i].key, "id") != 0) {
      met_error(out, ST_BAD_ARG);
      return;
    }
  }
  if (!fld_has(fields, "id")) {
    met_error(out, ST_SYNTAX);
    return;
  }
  const Article *article = reg_find_const(reg, fld_get(fields, "id"));
  if (article == NULL) {
    met_error(out, ST_NOT_FOUND);
    return;
  }
  Article pool[REG_CAP];
  int n = reg_collect(reg, "", false, pool, REG_CAP);
  int64_t total = reg_heat_total(pool, n);
  int64_t mean = n > 0 ? total / n : 0;
  srch_sort(pool, n, "heat");
  int64_t rank = 0;
  for (int i = 0; i < n; i += 1) {
    if (strcmp(pool[i].hid, article->hid) == 0) {
      rank = (int64_t)i + 1;
      break;
    }
  }
  int64_t delta = dom_heat(article) - mean;
  out_add(out, "INSIGHT %s %s %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64
               " %" PRId64,
          article->hid, article->cat, article->sent, article->reads, article->shares,
          dom_heat(article), rank, delta);
}
