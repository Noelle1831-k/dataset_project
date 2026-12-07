#include "common.h"

static const char *const SRCH_METRICS[] = {"power", "attr", "skill", "level"};
static const char *const SRCH_ROLES[] = {"warrior", "mage", "rogue", "cleric",
                                         "ranger"};

static int srch_cmp_rank(const void *left, const void *right)
{
  const SrchRankRow *a = (const SrchRankRow *)left;
  const SrchRankRow *b = (const SrchRankRow *)right;
  if (a->value != b->value) {
    return a->value > b->value ? -1 : 1;
  }
  return strcmp(a->hero->cid, b->hero->cid);
}

int64_t srch_measure(const DomCharacter *hero, const char *metric)
{
  if (strcmp(metric, "power") == 0) {
    return dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl, hero->xp);
  }
  if (strcmp(metric, "attr") == 0) {
    return hero->attr;
  }
  if (strcmp(metric, "skill") == 0) {
    return hero->skill;
  }
  if (strcmp(metric, "level") == 0) {
    return hero->lvl;
  }
  return 0;
}

const char *srch_filter(const RegRegistry *reg, const LexFields *fields,
                        SrchResult *out)
{
  static const char *const FILTER_KEYS[] = {"ROLE", "MINLVL", "MAXLVL",
                                            "MINPOWER"};
  const char *err = lex_require(fields, FILTER_KEYS, 4);
  if (err != NULL) {
    return err;
  }
  out->has_role = false;
  out->count = 0;
  if (lex_text(fields, "ROLE") != NULL) {
    out->has_role = true;
    err = lex_enum(fields, "ROLE", SRCH_ROLES, 5, "BAD_ROLE", out->role,
                   sizeof(out->role));
    if (err != NULL) {
      return err;
    }
  }
  int64_t low = 1;
  int64_t high = 60;
  int64_t floor = 0;
  err = lex_int(fields, "MINLVL", 1, 60, false, 1, &low);
  if (err == NULL) {
    err = lex_int(fields, "MAXLVL", 1, 60, false, 60, &high);
  }
  if (err == NULL) {
    err = lex_int(fields, "MINPOWER", 0, 10000, false, 0, &floor);
  }
  if (err != NULL) {
    return err;
  }
  if (low > high) {
    return "RANGE";
  }
  const DomCharacter *ordered[REG_MAX_ITEMS];
  int total = reg_order(reg, ordered);
  for (int index = 0; index < total; index++) {
    const DomCharacter *hero = ordered[index];
    if (out->has_role && strcmp(hero->role, out->role) != 0) {
      continue;
    }
    if (hero->lvl < low || hero->lvl > high) {
      continue;
    }
    int64_t power = dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl,
                                 hero->xp);
    if (power < floor) {
      continue;
    }
    out->rows[out->count] = hero;
    out->count++;
  }
  return NULL;
}

const char *srch_rank(const RegRegistry *reg, const LexFields *fields,
                      SrchRank *out)
{
  static const char *const RANK_KEYS[] = {"METRIC", "K"};
  const char *err = lex_require(fields, RANK_KEYS, 2);
  if (err != NULL) {
    return err;
  }
  int64_t limit = 0;
  err = lex_enum(fields, "METRIC", SRCH_METRICS, 4, "BAD_METRIC", out->metric,
                 sizeof(out->metric));
  if (err == NULL) {
    err = lex_int(fields, "K", 1, 20, false, 3, &limit);
  }
  if (err != NULL) {
    return err;
  }
  out->count = 0;
  for (int index = 0; index < reg->count; index++) {
    out->rows[index].hero = &reg->items[index];
    out->rows[index].value = srch_measure(&reg->items[index], out->metric);
  }
  out->total = reg->count;
  qsort(out->rows, (size_t)out->total, sizeof(out->rows[0]), srch_cmp_rank);
  out->count = out->total;
  if (limit < out->count) {
    out->count = (int)limit;
  }
  return NULL;
}
