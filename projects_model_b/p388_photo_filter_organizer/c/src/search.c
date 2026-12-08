#include "common.h"

/* Predicate filtering, range scanning and leaderboard selection. */

typedef struct {
  bool empty;
  bool has_category;
  bool has_style;
  bool has_tag;
  bool has_min;
  bool has_max;
  char category[TEXT_LEN];
  char style[STYLE_LEN];
  char tag[TAG_LEN];
  int64_t min_rating;
  int64_t max_rating;
} Predicates;

static StatusCode collect_predicates(const Fields *fields, Predicates *preds,
                                     Err *err) {
  /* Normalize FILTER predicates into one comparison bundle. */
  memset(preds, 0, sizeof(Predicates));
  preds->min_rating = 0;
  preds->max_rating = 100;
  if (fld_has(fields, "category")) {
    const char *raw = fld_get(fields, "category", "");
    preds->has_category = true;
    snprintf(preds->category, TEXT_LEN, "%s",
             strcmp(raw, "-") == 0 ? "" : raw);
  }
  if (fld_has(fields, "style")) {
    preds->has_style = true;
    if (lex_style(fld_get(fields, "style", ""), preds->style, STYLE_LEN, err) !=
        ST_OK) {
      return ST_BAD_ARG;
    }
  }
  if (fld_has(fields, "tag")) {
    const char *raw = fld_get(fields, "tag", "");
    size_t k;
    preds->has_tag = true;
    if (strlen(raw) >= TAG_LEN) {
      *err = "BAD_SYNTAX";
      return ST_BAD_ARG;
    }
    for (k = 0; raw[k] != '\0'; k++) {
      preds->tag[k] = (char)tolower((unsigned char)raw[k]);
    }
    preds->tag[k] = '\0';
  }
  if (fld_has(fields, "min_rating")) {
    preds->has_min = true;
    if (dom_rating(fld_get(fields, "min_rating", ""), &preds->min_rating, err) !=
        ST_OK) {
      return ST_BAD_ARG;
    }
  }
  if (fld_has(fields, "max_rating")) {
    preds->has_max = true;
    if (dom_rating(fld_get(fields, "max_rating", ""), &preds->max_rating, err) !=
        ST_OK) {
      return ST_BAD_ARG;
    }
  }
  if (preds->has_min && preds->has_max &&
      preds->min_rating > preds->max_rating) {
    preds->empty = true;
  }
  return ST_OK;
}

static bool record_matches(const Filter *record, const Predicates *preds) {
  /* Conjunctive predicate evaluation with explicit guard clauses. */
  int t;
  bool tag_found = false;
  if (preds->empty) {
    return false;
  }
  if (preds->has_category) {
    const char *group = record->category[0] == '\0' ? "-" : record->category;
    const char *wanted = preds->category[0] == '\0' ? "-" : preds->category;
    if (strcmp(group, wanted) != 0) {
      return false;
    }
  }
  if (preds->has_style && strcmp(record->style, preds->style) != 0) {
    return false;
  }
  if (preds->has_tag) {
    for (t = 0; t < record->tag_count; t++) {
      if (strcmp(record->tags[t], preds->tag) == 0) {
        tag_found = true;
        break;
      }
    }
    if (!tag_found) {
      return false;
    }
  }
  if (preds->has_min && record->rating < preds->min_rating) {
    return false;
  }
  if (preds->has_max && record->rating > preds->max_rating) {
    return false;
  }
  return true;
}

static bool ranks_before(const Filter *left, const Filter *right) {
  /* FILTER ordering: rating desc, uses desc, identifier asc. */
  if (left->rating != right->rating) {
    return left->rating > right->rating;
  }
  if (left->uses != right->uses) {
    return left->uses > right->uses;
  }
  return strcmp(left->id, right->id) < 0;
}

static void sort_rows(Filter **rows, int count) {
  /* Stable insertion sort over pointer rows. */
  int i;
  for (i = 1; i < count; i++) {
    Filter *held = rows[i];
    int j = i;
    while (j > 0 && ranks_before(held, rows[j - 1])) {
      rows[j] = rows[j - 1];
      j--;
    }
    rows[j] = held;
  }
}

StatusCode srch_filter(Registry *reg, const Fields *fields, Out *out, Err *err) {
  /* Render predicate matches in rank order. */
  Predicates preds;
  Filter *rows[MAX_FILTERS];
  int count = 0;
  int i;
  if (collect_predicates(fields, &preds, err) != ST_OK) {
    return ST_BAD_ARG;
  }
  for (i = 0; i < reg->count; i++) {
    if (record_matches(&reg->items[i], &preds)) {
      rows[count++] = &reg->items[i];
    }
  }
  sort_rows(rows, count);
  out_add(out, "OK FILTER %d", count);
  for (i = 0; i < count; i++) {
    char joined[TAG_LEN * MAX_TAGS];
    size_t used = 0;
    int t;
    joined[0] = '\0';
    for (t = 0; t < rows[i]->tag_count; t++) {
      size_t span = strlen(rows[i]->tags[t]);
      if (t > 0) {
        joined[used++] = ',';
      }
      memcpy(joined + used, rows[i]->tags[t], span);
      used += span;
      joined[used] = '\0';
    }
    out_add(out, "%s %s %" PRId64 " %" PRId64 " %s %s", rows[i]->id,
            rows[i]->style, rows[i]->rating, rows[i]->uses,
            rows[i]->category[0] == '\0' ? "-" : rows[i]->category,
            rows[i]->tag_count == 0 ? "-" : joined);
  }
  return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, const Fields *fields, Out *out,
                            Err *err) {
  /* Rank records by uses desc, rating desc, identifier asc. */
  const char *raw = fld_get(fields, "k", "");
  Filter *pool[MAX_FILTERS];
  int count = 0;
  int64_t k = 0;
  size_t index;
  bool only_style = fld_has(fields, "style");
  char style[STYLE_LEN];
  if (raw[0] == '\0') {
    *err = "BAD_K";
    return ST_BAD_ARG;
  }
  for (index = 0; raw[index] != '\0'; index++) {
    if (!isdigit((unsigned char)raw[index])) {
      *err = "BAD_K";
      return ST_BAD_ARG;
    }
    if (k < 100) {
      k = k * 10 + (raw[index] - '0');
    }
  }
  if (k < 1) {
    *err = "BAD_K";
    return ST_BAD_ARG;
  }
  if (k > 100) {
    k = 100;
  }
  style[0] = '\0';
  if (only_style) {
    if (lex_style(fld_get(fields, "style", ""), style, STYLE_LEN, err) != ST_OK) {
      return ST_BAD_ARG;
    }
  }
  for (index = 0; index < (size_t)reg->count; index++) {
    if (only_style && strcmp(reg->items[index].style, style) != 0) {
      continue;
    }
    pool[count++] = &reg->items[index];
  }
  {
    int i;
    for (i = 1; i < count; i++) {
      Filter *held = pool[i];
      int j = i;
      while (j > 0) {
        Filter *prev = pool[j - 1];
        int better = 0;
        if (held->uses != prev->uses) {
          better = held->uses > prev->uses;
        } else if (held->rating != prev->rating) {
          better = held->rating > prev->rating;
        } else {
          better = strcmp(held->id, prev->id) < 0;
        }
        if (!better) {
          break;
        }
        pool[j] = prev;
        j--;
      }
      pool[j] = held;
    }
  }
  {
    int64_t limit = (int64_t)count < k ? (int64_t)count : k;
    int64_t i;
    out_add(out, "OK LEADERBOARD %" PRId64, limit);
    for (i = 0; i < limit; i++) {
      out_add(out, "%" PRId64 " %s %" PRId64 " %" PRId64, i + 1, pool[i]->id,
              pool[i]->uses, pool[i]->rating);
    }
  }
  return ST_OK;
}
