#include "common.h"

static const char *const OPS_REGISTER_KEYS[] = {
  "ID", "NAME", "ROLE", "LVL", "XP", "ATTR", "SKILL"
};

static const char *const OPS_INVEST_KEYS[] = {"ID", "STAT", "PTS"};
static const char *const OPS_PLAN_KEYS[] = {"ID", "PATH", "STEPS"};
static const char *const OPS_ROLLBACK_KEYS[] = {"ID"};
static const char *const OPS_STATS[] = {"attr", "skill"};

void ops_init(OpsEngine *engine)
{
  reg_init(&engine->registry);
  jrn_init(&engine->journal);
}

static void ops_role_table(const char **out, int *count)
{
  int total = dom_role_count();
  for (int index = 0; index < total; index++) {
    out[index] = dom_role_name(index);
  }
  *count = total;
}

static void ops_path_table(const char **out, int *count)
{
  int total = dom_path_count();
  for (int index = 0; index < total; index++) {
    out[index] = dom_path_name(index);
  }
  *count = total;
}

const char *ops_register(OpsEngine *engine, const LexFields *fields, OutLines *out)
{
  const char *err = lex_require(fields, OPS_REGISTER_KEYS, 7);
  if (err != NULL) {
    return err;
  }
  DomCharacter hero;
  memset(&hero, 0, sizeof(hero));
  err = lex_word(fields, "ID", 1, 8, hero.cid, sizeof(hero.cid));
  if (err != NULL) {
    return err;
  }
  err = lex_word(fields, "NAME", 1, 12, hero.name, sizeof(hero.name));
  if (err != NULL) {
    return err;
  }
  const char *role_table[8];
  int role_count = 0;
  ops_role_table(role_table, &role_count);
  err = lex_enum(fields, "ROLE", role_table, role_count, "BAD_ROLE", hero.role,
                 sizeof(hero.role));
  if (err != NULL) {
    return err;
  }
  int64_t lvl = 0;
  int64_t xp = 0;
  err = lex_int(fields, "LVL", 1, 60, true, 0, &lvl);
  if (err == NULL) {
    err = lex_int(fields, "XP", 0, 100000, false, 0, &xp);
  }
  if (err == NULL) {
    err = lex_int(fields, "ATTR", 0, 300, true, 0, &hero.attr);
  }
  if (err == NULL) {
    err = lex_int(fields, "SKILL", 0, 300, true, 0, &hero.skill);
  }
  if (err != NULL) {
    return err;
  }
  hero.lvl = lvl;
  hero.xp = xp;
  hero.pool = dom_base_pool(lvl);
  err = reg_add(&engine->registry, &hero);
  if (err != NULL) {
    return err;
  }
  int64_t power = dom_power_of(hero.role, hero.attr, hero.skill, hero.lvl, hero.xp);
  met_out_push(out,
               "OK REGISTERED id=%s name=%s role=%s lvl=%" PRId64 " power=%" PRId64
               " tier=%s pool=%" PRId64,
               hero.cid, hero.name, hero.role, hero.lvl, power,
               dom_tier_of(power), hero.pool);
  return NULL;
}

const char *ops_invest(OpsEngine *engine, const LexFields *fields, OutLines *out)
{
  const char *err = lex_require(fields, OPS_INVEST_KEYS, 3);
  if (err != NULL) {
    return err;
  }
  char cid[DOM_ID_MAX];
  char stat[DOM_ROLE_MAX];
  int64_t pts = 0;
  err = lex_word(fields, "ID", 1, 8, cid, sizeof(cid));
  if (err == NULL) {
    err = lex_enum(fields, "STAT", OPS_STATS, 2, "BAD_STAT", stat, sizeof(stat));
  }
  if (err == NULL) {
    err = lex_int(fields, "PTS", 1, 1000, true, 0, &pts);
  }
  if (err != NULL) {
    return err;
  }
  DomCharacter *hero = reg_get(&engine->registry, cid);
  if (hero == NULL) {
    return "NOT_FOUND";
  }
  if (pts > hero->pool) {
    return "NO_POINTS";
  }
  DomSnapshot snap;
  dom_snapshot(hero, &snap);
  jrn_record(&engine->journal, cid, &snap);
  if (strcmp(stat, "attr") == 0) {
    hero->attr += pts;
  } else {
    hero->skill += pts;
  }
  hero->pool -= pts;
  reg_note(&engine->registry);
  met_out_push(out,
               "OK INVEST id=%s stat=%s pts=%" PRId64 " attr=%" PRId64
               " skill=%" PRId64 " power=%" PRId64 " pool=%" PRId64,
               hero->cid, stat, pts, hero->attr, hero->skill,
               dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl, hero->xp),
               hero->pool);
  return NULL;
}

const char *ops_plan(OpsEngine *engine, const LexFields *fields, OutLines *out)
{
  const char *err = lex_require(fields, OPS_PLAN_KEYS, 3);
  if (err != NULL) {
    return err;
  }
  char cid[DOM_ID_MAX];
  char path[DOM_ROLE_MAX];
  int64_t steps = 0;
  err = lex_word(fields, "ID", 1, 8, cid, sizeof(cid));
  const char *path_table[8];
  int path_count = 0;
  ops_path_table(path_table, &path_count);
  if (err == NULL) {
    err = lex_enum(fields, "PATH", path_table, path_count, "BAD_PATH", path,
                   sizeof(path));
  }
  if (err == NULL) {
    err = lex_int(fields, "STEPS", 1, 6, false, 3, &steps);
  }
  if (err != NULL) {
    return err;
  }
  DomCharacter *hero = reg_get(&engine->registry, cid);
  if (hero == NULL) {
    return "NOT_FOUND";
  }
  if (hero->pool <= 0) {
    return "NO_POINTS";
  }
  int64_t attr_pct = 0;
  int64_t skill_pct = 0;
  dom_path_weights(path, &attr_pct, &skill_pct);
  int64_t base = hero->pool / steps;
  int64_t extra = hero->pool % steps;
  int64_t attr_total = 0;
  int64_t skill_total = 0;
  met_out_push(out, "OK PLAN id=%s path=%s steps=%" PRId64 " pool=%" PRId64,
               hero->cid, path, steps, hero->pool);
  for (int64_t index = 0; index < steps; index++) {
    int64_t budget = base + (index < extra ? 1 : 0);
    int64_t gain_attr = (budget * attr_pct) / 100;
    int64_t gain_skill = budget - gain_attr;
    attr_total += gain_attr;
    skill_total += gain_skill;
    int64_t projected = dom_power_of(hero->role, hero->attr + attr_total,
                                     hero->skill + skill_total, hero->lvl,
                                     hero->xp);
    met_out_push(out,
                 "STEP n=%" PRId64 " attr=%" PRId64 " skill=%" PRId64
                 " power=%" PRId64,
                 index + 1, gain_attr, gain_skill, projected);
  }
  met_out_push(out,
               "END PLAN steps=%" PRId64 " attr_total=%" PRId64
               " skill_total=%" PRId64,
               steps, attr_total, skill_total);
  return NULL;
}

const char *ops_rollback(OpsEngine *engine, const LexFields *fields, OutLines *out)
{
  const char *err = lex_require(fields, OPS_ROLLBACK_KEYS, 1);
  if (err != NULL) {
    return err;
  }
  char cid[DOM_ID_MAX];
  err = lex_word(fields, "ID", 1, 8, cid, sizeof(cid));
  if (err != NULL) {
    return err;
  }
  DomCharacter *hero = reg_get(&engine->registry, cid);
  if (hero == NULL) {
    return "NOT_FOUND";
  }
  DomSnapshot snap;
  if (!jrn_replay(&engine->journal, cid, &snap)) {
    return "EMPTY_JOURNAL";
  }
  dom_restore(hero, &snap);
  reg_note(&engine->registry);
  int64_t power = dom_power_of(hero->role, hero->attr, hero->skill, hero->lvl, hero->xp);
  met_out_push(out, "OK ROLLBACK id=%s attr=%" PRId64 " skill=%" PRId64
               " power=%" PRId64 " pool=%" PRId64 " depth=%d",
               hero->cid, hero->attr, hero->skill, power, hero->pool,
               jrn_depth(&engine->journal, cid));
  return NULL;
}
