#include "common.hpp"

namespace engine {

static std::vector<std::string> fail(const std::string& err) {
  return std::vector<std::string>{"ERR " + err};
}

static std::vector<std::string> pass(const std::string& line) {
  return std::vector<std::string>{line};
}

FieldResult ops_fieldInt(const Fields& fields, const std::string& key, i64 low, i64 high) {
  const TextResult text = lex_requireField(fields, key);
  if (text.status != Status::Ok) {
    FieldResult missing;
    missing.status = Status::BadArg;
    missing.err = text.err;
    return missing;
  }
  return lex_decodeRange(text.value, low, high);
}

std::vector<std::string> ops_roster(Registry& registry, const Fields& fields) {
  const std::string unknown = lex_rejectUnknown(fields, {"hid", "name", "power", "agility", "energy"});
  if (!unknown.empty()) {
    return fail(unknown);
  }
  const TextResult hid = lex_requireField(fields, "hid");
  if (hid.status != Status::Ok) {
    return fail(hid.err);
  }
  if (!lex_validId(hid.value)) {
    return fail("SYNTAX");
  }
  const TextResult name = lex_requireField(fields, "name");
  if (name.status != Status::Ok) {
    return fail(name.err);
  }
  if (!lex_validId(name.value)) {
    return fail("SYNTAX");
  }
  const FieldResult power = ops_fieldInt(fields, "power", POWER_MIN, POWER_MAX);
  if (power.status != Status::Ok) {
    return fail(power.err);
  }
  const FieldResult agility = ops_fieldInt(fields, "agility", AGILITY_MIN, AGILITY_MAX);
  if (agility.status != Status::Ok) {
    return fail(agility.err);
  }
  const FieldResult energy = ops_fieldInt(fields, "energy", ENERGY_MIN, ENERGY_MAX);
  if (energy.status != Status::Ok) {
    return fail(energy.err);
  }
  if (reg_findHero(registry, hid.value) != nullptr) {
    return fail("DUP_ID");
  }
  if (reg_heroCount(registry) >= MAX_HEROES) {
    return fail("FULL");
  }
  const Hero hero = dom_makeHero(hid.value, name.value, power.value, agility.value, energy.value);
  if (!dom_heroInvariant(hero)) {
    return fail("RANGE");
  }
  reg_addHero(registry, hero);
  return pass("OK ROSTER hid=" + hid.value + " energy=" + std::to_string(hero.energy)
              + " heroes=" + std::to_string(reg_heroCount(registry)));
}

std::vector<std::string> ops_summon(Registry& registry, const Fields& fields) {
  const std::string unknown = lex_rejectUnknown(fields, {"vid", "hp", "armor", "threat"});
  if (!unknown.empty()) {
    return fail(unknown);
  }
  const TextResult vid = lex_requireField(fields, "vid");
  if (vid.status != Status::Ok) {
    return fail(vid.err);
  }
  if (!lex_validId(vid.value)) {
    return fail("SYNTAX");
  }
  const FieldResult hp = ops_fieldInt(fields, "hp", HP_MIN, HP_MAX);
  if (hp.status != Status::Ok) {
    return fail(hp.err);
  }
  const FieldResult armor = ops_fieldInt(fields, "armor", 0, ARMOR_BPS_MAX);
  if (armor.status != Status::Ok) {
    return fail(armor.err);
  }
  const FieldResult threat = ops_fieldInt(fields, "threat", THREAT_MIN, THREAT_MAX);
  if (threat.status != Status::Ok) {
    return fail(threat.err);
  }
  if (reg_findVillain(registry, vid.value) != nullptr) {
    return fail("DUP_ID");
  }
  if (reg_villainCount(registry) >= MAX_VILLAINS) {
    return fail("FULL");
  }
  const Villain villain = dom_makeVillain(vid.value, hp.value, armor.value, threat.value);
  if (!dom_villainInvariant(villain)) {
    return fail("RANGE");
  }
  reg_addVillain(registry, villain);
  return pass("OK SUMMON vid=" + vid.value + " hp=" + std::to_string(villain.hp)
              + " villains=" + std::to_string(reg_villainCount(registry)));
}

std::vector<std::string> ops_strike(Registry& registry, Journal& journal, const Fields& fields) {
  const std::string unknown = lex_rejectUnknown(fields, {"hid", "vid", "combo"});
  if (!unknown.empty()) {
    return fail(unknown);
  }
  const TextResult hid = lex_requireField(fields, "hid");
  if (hid.status != Status::Ok) {
    return fail(hid.err);
  }
  const TextResult vid = lex_requireField(fields, "vid");
  if (vid.status != Status::Ok) {
    return fail(vid.err);
  }
  const FieldResult combo = ops_fieldInt(fields, "combo", COMBO_MIN, COMBO_MAX);
  if (combo.status != Status::Ok) {
    return fail(combo.err);
  }
  Hero* hero = reg_findHero(registry, hid.value);
  if (hero == nullptr) {
    return fail("NO_HERO");
  }
  Villain* villain = reg_findVillain(registry, vid.value);
  if (villain == nullptr) {
    return fail("NO_VILLAIN");
  }
  if (dom_villainDefeated(*villain)) {
    return fail("DEFEATED");
  }
  const i64 cost = dom_comboCost(combo.value);
  if (hero->energy < cost) {
    return fail("LOW_ENERGY");
  }
  if (jrn_full(journal)) {
    return fail("FULL");
  }
  const i64 energyBefore = hero->energy;
  const i64 hpBefore = villain->hp;
  const i64 damage = dom_strikeDamage(hero->power, hero->agility, combo.value, villain->armor, villain->hp);
  const i64 crit = combo.value >= CRIT_COMBO ? 1 : 0;
  hero->energy = energyBefore - cost;
  hero->strikes += 1;
  hero->totalDamage += damage;
  villain->hp = hpBefore - damage;
  villain->strikes += 1;
  villain->totalDamage += damage;
  jrn_record(journal, hero->hid, villain->vid, energyBefore, hpBefore, damage);
  const i64 defeated = dom_villainDefeated(*villain) ? 1 : 0;
  return pass("OK STRIKE hid=" + hero->hid + " vid=" + villain->vid + " damage="
              + std::to_string(damage) + " hp=" + std::to_string(villain->hp)
              + " crit=" + std::to_string(crit) + " defeated=" + std::to_string(defeated));
}

std::vector<std::string> ops_rollback(Registry& registry, Journal& journal, const Fields& fields) {
  const std::string unknown = lex_rejectUnknown(fields, {"n"});
  if (!unknown.empty()) {
    return fail(unknown);
  }
  const FieldResult count = ops_fieldInt(fields, "n", TOPK_MIN, TOPK_MAX);
  if (count.status != Status::Ok) {
    return fail(count.err);
  }
  const i64 undone = jrn_rollback(journal, registry, count.value);
  if (undone < 0) {
    return fail("NO_HISTORY");
  }
  return pass("OK ROLLBACK n=" + std::to_string(count.value) + " remaining="
              + std::to_string(jrn_size(journal)));
}

}  // namespace engine
