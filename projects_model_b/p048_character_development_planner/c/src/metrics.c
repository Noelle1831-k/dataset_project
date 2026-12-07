#include "common.h"

void met_out_reset(OutLines *out)
{
  out->count = 0;
}

void met_out_push(OutLines *out, const char *fmt, ...)
{
  if (out->count >= OUT_MAX_LINES) {
    return;
  }
  va_list args;
  va_start(args, fmt);
  vsnprintf(out->lines[out->count], OUT_LINE_MAX, fmt, args);
  va_end(args);
  out->count++;
}

static int met_cmp_i64(const void *left, const void *right)
{
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

int64_t met_mean(const int64_t *values, int count)
{
  if (count <= 0) {
    return 0;
  }
  int64_t total = 0;
  for (int index = 0; index < count; index++) {
    total += values[index];
  }
  return total / (int64_t)count;
}

int64_t met_median(const int64_t *ordered, int count)
{
  if (count <= 0) {
    return 0;
  }
  int middle = count / 2;
  if (count % 2 == 1) {
    return ordered[middle];
  }
  return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_percentile(const int64_t *ordered, int count, int pct)
{
  if (count <= 0) {
    return 0;
  }
  int index = (int)(((int64_t)(count - 1) * pct) / 100);
  return ordered[index];
}

int64_t met_outliers(const int64_t *values, int count, int64_t mean)
{
  int64_t total = 0;
  for (int index = 0; index < count; index++) {
    if (values[index] * 100 > mean * 200) {
      total++;
    }
  }
  return total;
}

void met_summarize(int64_t *values, int count, MetStats *out)
{
  qsort(values, (size_t)count, sizeof(values[0]), met_cmp_i64);
  out->count = count;
  out->mean = met_mean(values, count);
  out->median = met_median(values, count);
  out->p90 = met_percentile(values, count, 90);
  out->min_value = count > 0 ? values[0] : 0;
  out->max_value = count > 0 ? values[count - 1] : 0;
  out->outliers = met_outliers(values, count, out->mean);
}

const char *met_render_filter(const SrchResult *result, OutLines *out)
{
  met_out_push(out, "OK FILTER n=%d", result->count);
  for (int index = 0; index < result->count; index++) {
    const DomCharacter *hero = result->rows[index];
    int64_t power = dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl,
                                 hero->xp);
    met_out_push(out, "ROW id=%s name=%s role=%s lvl=%" PRId64 " power=%" PRId64,
                 hero->cid, hero->name, hero->role, hero->lvl, power);
  }
  return NULL;
}

const char *met_render_rank(const SrchRank *rank, OutLines *out)
{
  met_out_push(out, "OK LEADERBOARD metric=%s n=%d", rank->metric, rank->count);
  for (int index = 0; index < rank->count; index++) {
    met_out_push(out, "RANK r=%d id=%s value=%" PRId64, index + 1,
                 rank->rows[index].hero->cid, rank->rows[index].value);
  }
  return NULL;
}

static const char *met_render_character(const RegRegistry *reg,
                                        const LexFields *fields, OutLines *out)
{
  char cid[DOM_ID_MAX];
  const char *err = lex_word(fields, "ID", 1, 8, cid, sizeof(cid));
  if (err != NULL) {
    return err;
  }
  DomCharacter *hero = reg_get((RegRegistry *)reg, cid);
  if (hero == NULL) {
    return "NOT_FOUND";
  }
  int64_t bonus = hero->lvl * 5 + hero->xp / 100;
  int64_t power = dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl,
                               hero->xp);
  int64_t weighted = power - bonus;
  met_out_push(out, "OK REPORT id=%s", hero->cid);
  met_out_push(out, "CHAR name=%s role=%s lvl=%" PRId64 " xp=%" PRId64
               " attr=%" PRId64 " skill=%" PRId64 " pool=%" PRId64,
               hero->name, hero->role, hero->lvl, hero->xp, hero->attr,
               hero->skill, hero->pool);
  met_out_push(out, "POWER total=%" PRId64 " weighted=%" PRId64
               " bonus=%" PRId64 " tier=%s",
               power, weighted, bonus, dom_tier_of(power));
  return NULL;
}

const char *met_render_report(const RegRegistry *reg, const LexFields *fields,
                              OutLines *out)
{
  static const char *const REPORT_KEYS[] = {"ID"};
  const char *err = lex_require(fields, REPORT_KEYS, 1);
  if (err != NULL) {
    return err;
  }
  if (lex_text(fields, "ID") != NULL) {
    return met_render_character(reg, fields, out);
  }
  const DomCharacter *ordered[REG_MAX_ITEMS];
  int total = reg_order(reg, ordered);
  int64_t powers[REG_MAX_ITEMS];
  for (int index = 0; index < total; index++) {
    const DomCharacter *hero = ordered[index];
    powers[index] = dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl,
                                 hero->xp);
  }
  MetStats stats;
  met_summarize(powers, total, &stats);
  met_out_push(out, "OK REPORT count=%d mutations=%" PRId64, total,
               reg->mutations);
  met_out_push(out, "STAT count=%" PRId64 " mean=%" PRId64 " median=%" PRId64
               " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64 " outliers=%" PRId64,
               stats.count, stats.mean, stats.median, stats.p90, stats.min_value,
               stats.max_value, stats.outliers);
  char roles[REG_MAX_ITEMS][DOM_ROLE_MAX];
  int role_count = reg_roles(reg, roles);
  for (int index = 0; index < role_count; index++) {
    const DomCharacter *members[REG_MAX_ITEMS];
    int count = reg_members(reg, roles[index], members);
    int64_t power_sum = 0;
    for (int slot = 0; slot < count; slot++) {
      const DomCharacter *hero = members[slot];
      power_sum += dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl,
                                hero->xp);
    }
    met_out_push(out, "ROLE role=%s n=%d power_sum=%" PRId64, roles[index], count,
                 power_sum);
  }
  return NULL;
}
