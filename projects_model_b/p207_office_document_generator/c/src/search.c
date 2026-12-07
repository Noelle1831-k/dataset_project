#include "common.h"

static const char *const kFilterKeys[] = {"kind", "style", "minwords"};
static const char *const kRankKeys[] = {"k"};

static bool srch_matches(const Document *doc, bool has_kind, const char *kind,
                         bool has_style, const char *style, bool has_min,
                         int64_t min_words) {
  if (has_kind && strcmp(doc->kind, kind) != 0) {
    return false;
  }
  if (has_style && strcmp(doc->style, style) != 0) {
    return false;
  }
  if (has_min && doc->words < min_words) {
    return false;
  }
  return true;
}

StatusCode srch_filter(const Registry *reg, TokenList *args) {
  PairList pairs;
  Document sorted[REG_MAX_DOCS];
  const char *kind = NULL;
  const char *style = NULL;
  bool has_kind = false;
  bool has_style = false;
  bool has_min = false;
  int64_t min_words = 0;
  int count = 0;
  int matches = 0;
  int index = 0;
  if (lex_pairs(args, &pairs, kFilterKeys, 3) != ST_OK) {
    return ST_SYNTAX;
  }
  kind = lex_get(&pairs, "kind");
  style = lex_get(&pairs, "style");
  has_kind = kind != NULL;
  has_style = style != NULL;
  if (lex_get(&pairs, "minwords") != NULL) {
    if (lex_int(lex_get(&pairs, "minwords"), 0, 100000, &min_words) != ST_OK) {
      return ST_BAD_ARG;
    }
    has_min = true;
  }
  count = reg_sorted_ids(reg, sorted);
  for (index = 0; index < count; index++) {
    if (srch_matches(&sorted[index], has_kind, kind, has_style, style, has_min,
                     min_words)) {
      matches++;
    }
  }
  printf("OK filter count=%d\n", matches);
  for (index = 0; index < count; index++) {
    const Document *doc = &sorted[index];
    if (srch_matches(doc, has_kind, kind, has_style, style, has_min, min_words)) {
      printf("DOC id=%s score=%" PRId64 "\n", doc->id, dom_score(doc));
    }
  }
  return ST_OK;
}

static int srch_cmp_rank(const void *left, const void *right) {
  const Document *a = (const Document *)left;
  const Document *b = (const Document *)right;
  int64_t score_a = dom_score(a);
  int64_t score_b = dom_score(b);
  if (score_a != score_b) {
    return score_a > score_b ? -1 : 1;
  }
  return strcmp(a->id, b->id);
}

StatusCode srch_rank(const Registry *reg, TokenList *args) {
  PairList pairs;
  Document sorted[REG_MAX_DOCS];
  int64_t limit = 5;
  int count = 0;
  int take = 0;
  int index = 0;
  if (lex_pairs(args, &pairs, kRankKeys, 1) != ST_OK) {
    return ST_SYNTAX;
  }
  if (lex_get(&pairs, "k") != NULL) {
    if (lex_int(lex_get(&pairs, "k"), 1, 100, &limit) != ST_OK) {
      return ST_BAD_ARG;
    }
  }
  count = reg_sorted_ids(reg, sorted);
  qsort(sorted, (size_t)count, sizeof(Document), srch_cmp_rank);
  take = (int)limit;
  if (take > count) {
    take = count;
  }
  for (index = 0; index < take; index++) {
    printf("RANK %d id=%s score=%" PRId64 "\n", index + 1, sorted[index].id,
           dom_score(&sorted[index]));
  }
  printf("OK rank count=%d\n", take);
  return ST_OK;
}
