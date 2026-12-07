#include "common.h"

static const char *const kInspectKeys[] = {"id"};

static int met_cmp_words(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  if (a < b) {
    return -1;
  }
  return a > b ? 1 : 0;
}

static size_t met_percentile(size_t count, size_t percent) {
  size_t index = (count * percent + 99) / 100 - 1;
  if (index > count - 1) {
    index = count - 1;
  }
  return index;
}

StatusCode met_report(const Registry *reg) {
  int64_t values[REG_MAX_DOCS];
  int64_t total_words = 0;
  int64_t total_score = 0;
  int64_t mean_words = 0;
  int64_t mean_score = 0;
  int64_t median_words = 0;
  int64_t p90_words = 0;
  int64_t outliers = 0;
  int count = reg->count;
  int index = 0;
  for (index = 0; index < count; index++) {
    const Document *doc = &reg->docs[index];
    values[index] = doc->words;
    total_words += doc->words;
    total_score += dom_score(doc);
  }
  if (count > 0) {
    mean_words = total_words / (int64_t)count;
    mean_score = total_score / (int64_t)count;
    qsort(values, (size_t)count, sizeof(int64_t), met_cmp_words);
    if (count % 2 == 1) {
      median_words = values[count / 2];
    } else {
      median_words = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    p90_words = values[met_percentile((size_t)count, 90)];
    for (index = 0; index < count; index++) {
      if (values[index] > 2 * mean_words) {
        outliers++;
      }
    }
  }
  printf("OK report count=%d\n", count);
  printf("STAT total_words=%" PRId64 " mean_words=%" PRId64
         " median_words=%" PRId64 " p90_words=%" PRId64
         " outliers=%" PRId64 " total_score=%" PRId64
         " mean_score=%" PRId64 "\n",
         total_words, mean_words, median_words, p90_words, outliers,
         total_score, mean_score);
  return ST_OK;
}

StatusCode met_inspect(const Registry *reg, TokenList *args) {
  PairList pairs;
  char id[DOC_ID_CAP];
  const Document *doc = NULL;
  if (lex_pairs(args, &pairs, kInspectKeys, 1) != ST_OK) {
    return ST_SYNTAX;
  }
  if (lex_get(&pairs, "id") == NULL || lex_exact(&pairs, kInspectKeys, 1) != ST_OK) {
    return ST_SYNTAX;
  }
  if (lex_id(lex_get(&pairs, "id"), id, sizeof(id)) != ST_OK) {
    return ST_BAD_ARG;
  }
  doc = reg_get(reg, id);
  if (doc == NULL) {
    return ST_NOT_FOUND;
  }
  printf("OK inspect id=%s kind=%s style=%s words=%" PRId64 " tables=%" PRId64
         " images=%" PRId64 " score=%" PRId64 " created=%" PRId64
         " updated=%" PRId64 "\n",
         doc->id, doc->kind, doc->style, doc->words, doc->tables, doc->images,
         dom_score(doc), doc->created, doc->updated);
  return ST_OK;
}
