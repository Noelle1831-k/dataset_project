#include "common.h"

static void ops_error(const char *code) {
  printf("ERR %s\n", code);
}

bool ops_field_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   int64_t *value, const char **err) {
  const char *text = NULL;
  if (!lex_require_field(fields, key, &text)) {
    *err = "ARG";
    return false;
  }
  return lex_decode_range(text, low, high, value, err);
}

void ops_roster(Registry *registry, const Fields *fields) {
  static const char *const allowed[] = {"hid", "name", "power", "agility", "energy"};
  if (!lex_reject_unknown(fields, allowed, 5)) {
    ops_error("SYNTAX");
    return;
  }
  const char *hid = NULL;
  if (!lex_require_field(fields, "hid", &hid)) {
    ops_error("ARG");
    return;
  }
  if (!lex_valid_id(hid)) {
    ops_error("SYNTAX");
    return;
  }
  const char *name = NULL;
  if (!lex_require_field(fields, "name", &name)) {
    ops_error("ARG");
    return;
  }
  if (!lex_valid_id(name)) {
    ops_error("SYNTAX");
    return;
  }
  int64_t power = 0;
  int64_t agility = 0;
  int64_t energy = 0;
  const char *err = NULL;
  if (!ops_field_int(fields, "power", POWER_MIN, POWER_MAX, &power, &err)) {
    ops_error(err);
    return;
  }
  if (!ops_field_int(fields, "agility", AGILITY_MIN, AGILITY_MAX, &agility, &err)) {
    ops_error(err);
    return;
  }
  if (!ops_field_int(fields, "energy", ENERGY_MIN, ENERGY_MAX, &energy, &err)) {
    ops_error(err);
    return;
  }
  if (reg_find_hero(registry, hid) != NULL) {
    ops_error("DUP_ID");
    return;
  }
  if (reg_hero_count(registry) >= MAX_HEROES) {
    ops_error("FULL");
    return;
  }
  const Hero hero = dom_make_hero(hid, name, power, agility, energy);
  if (!dom_hero_invariant(&hero)) {
    ops_error("RANGE");
    return;
  }
  reg_add_hero(registry, &hero);
  printf("OK ROSTER hid=%s energy=%" PRId64 " heroes=%d\n",
         hero.hid, hero.energy, reg_hero_count(registry));
}

void ops_summon(Registry *registry, const Fields *fields) {
  static const char *const allowed[] = {"vid", "hp", "armor", "threat"};
  if (!lex_reject_unknown(fields, allowed, 4)) {
    ops_error("SYNTAX");
    return;
  }
  const char *vid = NULL;
  if (!lex_require_field(fields, "vid", &vid)) {
    ops_error("ARG");
    return;
  }
  if (!lex_valid_id(vid)) {
    ops_error("SYNTAX");
    return;
  }
  int64_t hp = 0;
  int64_t armor = 0;
  int64_t threat = 0;
  const char *err = NULL;
  if (!ops_field_int(fields, "hp", HP_MIN, HP_MAX, &hp, &err)) {
    ops_error(err);
    return;
  }
  if (!ops_field_int(fields, "armor", 0, ARMOR_BPS_MAX, &armor, &err)) {
    ops_error(err);
    return;
  }
  if (!ops_field_int(fields, "threat", THREAT_MIN, THREAT_MAX, &threat, &err)) {
    ops_error(err);
    return;
  }
  if (reg_find_villain(registry, vid) != NULL) {
    ops_error("DUP_ID");
    return;
  }
  if (reg_villain_count(registry) >= MAX_VILLAINS) {
    ops_error("FULL");
    return;
  }
  const Villain villain = dom_make_villain(vid, hp, armor, threat);
  if (!dom_villain_invariant(&villain)) {
    ops_error("RANGE");
    return;
  }
  reg_add_villain(registry, &villain);
  printf("OK SUMMON vid=%s hp=%" PRId64 " villains=%d\n",
         villain.vid, villain.hp, reg_villain_count(registry));
}

void ops_strike(Registry *registry, Journal *journal, const Fields *fields) {
  static const char *const allowed[] = {"hid", "vid", "combo"};
  if (!lex_reject_unknown(fields, allowed, 3)) {
    ops_error("SYNTAX");
    return;
  }
  const char *hid = NULL;
  const char *vid = NULL;
  if (!lex_require_field(fields, "hid", &hid)) {
    ops_error("ARG");
    return;
  }
  if (!lex_require_field(fields, "vid", &vid)) {
    ops_error("ARG");
    return;
  }
  int64_t combo = 0;
  const char *err = NULL;
  if (!ops_field_int(fields, "combo", COMBO_MIN, COMBO_MAX, &combo, &err)) {
    ops_error(err);
    return;
  }
  Hero *hero = reg_find_hero(registry, hid);
  if (hero == NULL) {
    ops_error("NO_HERO");
    return;
  }
  Villain *villain = reg_find_villain(registry, vid);
  if (villain == NULL) {
    ops_error("NO_VILLAIN");
    return;
  }
  if (dom_villain_defeated(villain)) {
    ops_error("DEFEATED");
    return;
  }
  const int64_t cost = dom_combo_cost(combo);
  if (hero->energy < cost) {
    ops_error("LOW_ENERGY");
    return;
  }
  if (jrn_full(journal)) {
    ops_error("FULL");
    return;
  }
  const int64_t energy_before = hero->energy;
  const int64_t hp_before = villain->hp;
  const int64_t damage = dom_strike_damage(hero->power, hero->agility, combo, villain->armor, villain->hp);
  const int64_t crit = combo >= CRIT_COMBO ? 1 : 0;
  hero->energy = energy_before - cost;
  hero->strikes++;
  hero->total_damage += damage;
  villain->hp = hp_before - damage;
  villain->strikes++;
  villain->total_damage += damage;
  jrn_record(journal, hero->hid, villain->vid, energy_before, hp_before, damage);
  const int64_t defeated = dom_villain_defeated(villain) ? 1 : 0;
  printf("OK STRIKE hid=%s vid=%s damage=%" PRId64 " hp=%" PRId64 " crit=%" PRId64
         " defeated=%" PRId64 "\n",
         hero->hid, villain->vid, damage, villain->hp, crit, defeated);
}

void ops_rollback(Registry *registry, Journal *journal, const Fields *fields) {
  static const char *const allowed[] = {"n"};
  if (!lex_reject_unknown(fields, allowed, 1)) {
    ops_error("SYNTAX");
    return;
  }
  int64_t count = 0;
  const char *err = NULL;
  if (!ops_field_int(fields, "n", TOPK_MIN, TOPK_MAX, &count, &err)) {
    ops_error(err);
    return;
  }
  const int64_t undone = jrn_rollback(journal, registry, count);
  if (undone < 0) {
    ops_error("NO_HISTORY");
    return;
  }
  printf("OK ROLLBACK n=%" PRId64 " remaining=%" PRId64 "\n", count, jrn_size(journal));
}
