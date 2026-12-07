#include "common.h"

typedef struct {
  const char *name;
  int64_t attr_pct;
  int64_t skill_pct;
} DomWeights;

static const DomWeights DOM_ROLES[] = {
  {"warrior", 70, 30},
  {"mage", 30, 70},
  {"rogue", 40, 60},
  {"cleric", 35, 65},
  {"ranger", 55, 45}
};

static const DomWeights DOM_PATHS[] = {
  {"bulwark", 70, 30},
  {"arcana", 25, 75},
  {"hybrid", 50, 50}
};

static int dom_lookup(const DomWeights *table, int count, const char *name,
                      int64_t *attr_pct, int64_t *skill_pct)
{
  for (int index = 0; index < count; index++) {
    if (strcmp(table[index].name, name) == 0) {
      *attr_pct = table[index].attr_pct;
      *skill_pct = table[index].skill_pct;
      return 1;
    }
  }
  return 0;
}

int dom_role_count(void)
{
  return (int)(sizeof(DOM_ROLES) / sizeof(DOM_ROLES[0]));
}

const char *dom_role_name(int index)
{
  if (index < 0 || index >= dom_role_count()) {
    return "";
  }
  return DOM_ROLES[index].name;
}

int dom_role_weights(const char *role, int64_t *attr_pct, int64_t *skill_pct)
{
  return dom_lookup(DOM_ROLES, dom_role_count(), role, attr_pct, skill_pct);
}

int dom_path_weights(const char *path, int64_t *attr_pct, int64_t *skill_pct)
{
  int count = (int)(sizeof(DOM_PATHS) / sizeof(DOM_PATHS[0]));
  return dom_lookup(DOM_PATHS, count, path, attr_pct, skill_pct);
}

int dom_path_count(void)
{
  return (int)(sizeof(DOM_PATHS) / sizeof(DOM_PATHS[0]));
}

const char *dom_path_name(int index)
{
  if (index < 0 || index >= dom_path_count()) {
    return "";
  }
  return DOM_PATHS[index].name;
}

int64_t dom_base_pool(int64_t level)
{
  return 8 + level * 2;
}

int64_t dom_power_of(const char *role, int64_t attr, int64_t skill, int64_t lvl,
                     int64_t xp)
{
  int64_t attr_pct = 0;
  int64_t skill_pct = 0;
  if (!dom_role_weights(role, &attr_pct, &skill_pct)) {
    return 0;
  }
  int64_t weighted = (attr * attr_pct + skill * skill_pct) / 100;
  return weighted + lvl * 5 + xp / 100;
}

const char *dom_tier_of(int64_t power)
{
  if (power >= 150) {
    return "legend";
  }
  if (power >= 100) {
    return "elite";
  }
  if (power >= 60) {
    return "veteran";
  }
  if (power >= 30) {
    return "journeyman";
  }
  return "novice";
}

void dom_snapshot(const DomCharacter *hero, DomSnapshot *out)
{
  out->attr = hero->attr;
  out->skill = hero->skill;
  out->pool = hero->pool;
}

void dom_restore(DomCharacter *hero, const DomSnapshot *snap)
{
  hero->attr = snap->attr;
  hero->skill = snap->skill;
  hero->pool = snap->pool;
}
