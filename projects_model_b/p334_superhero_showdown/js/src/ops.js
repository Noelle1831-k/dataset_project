"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function fail(err) {
  return { ok: false, lines: ["ERR " + err] };
}

function pass(line) {
  return { ok: true, lines: [line] };
}

function fieldInt(fields, key, low, high) {
  const field = lexer.requireField(fields, key);
  if (!field.ok) return field;
  return lexer.decodeRange(field.value, low, high);
}

function createEngine(registry, log) {
  function roster(fields) {
    const unknown = lexer.rejectUnknown(fields, ["hid", "name", "power", "agility", "energy"]);
    if (unknown) return fail(unknown);
    const hid = lexer.requireField(fields, "hid");
    if (!hid.ok) return fail(hid.err);
    if (!lexer.validId(hid.value)) return fail("SYNTAX");
    const name = lexer.requireField(fields, "name");
    if (!name.ok) return fail(name.err);
    if (!lexer.validId(name.value)) return fail("SYNTAX");
    const power = fieldInt(fields, "power", domain.POWER_MIN, domain.POWER_MAX);
    if (!power.ok) return fail(power.err);
    const agility = fieldInt(fields, "agility", domain.AGILITY_MIN, domain.AGILITY_MAX);
    if (!agility.ok) return fail(agility.err);
    const energy = fieldInt(fields, "energy", domain.ENERGY_MIN, domain.ENERGY_MAX);
    if (!energy.ok) return fail(energy.err);
    if (registry.getHero(hid.value) !== undefined) return fail("DUP_ID");
    if (registry.heroCount() >= domain.MAX_HEROES) return fail("FULL");
    const hero = domain.buildHero(hid.value, name.value, power.value, agility.value, energy.value);
    if (hero === null || !domain.heroInvariant(hero)) return fail("RANGE");
    registry.addHero(hero);
    return pass("OK ROSTER hid=" + hero.hid + " energy=" + hero.energy
      + " heroes=" + registry.heroCount());
  }

  function summon(fields) {
    const unknown = lexer.rejectUnknown(fields, ["vid", "hp", "armor", "threat"]);
    if (unknown) return fail(unknown);
    const vid = lexer.requireField(fields, "vid");
    if (!vid.ok) return fail(vid.err);
    if (!lexer.validId(vid.value)) return fail("SYNTAX");
    const hp = fieldInt(fields, "hp", domain.HP_MIN, domain.HP_MAX);
    if (!hp.ok) return fail(hp.err);
    const armor = fieldInt(fields, "armor", 0, domain.ARMOR_BPS_MAX);
    if (!armor.ok) return fail(armor.err);
    const threat = fieldInt(fields, "threat", domain.THREAT_MIN, domain.THREAT_MAX);
    if (!threat.ok) return fail(threat.err);
    if (registry.getVillain(vid.value) !== undefined) return fail("DUP_ID");
    if (registry.villainCount() >= domain.MAX_VILLAINS) return fail("FULL");
    const villain = domain.buildVillain(vid.value, hp.value, armor.value, threat.value);
    if (villain === null || !domain.villainInvariant(villain)) return fail("RANGE");
    registry.addVillain(villain);
    return pass("OK SUMMON vid=" + villain.vid + " hp=" + villain.hp
      + " villains=" + registry.villainCount());
  }

  function strike(fields) {
    const unknown = lexer.rejectUnknown(fields, ["hid", "vid", "combo"]);
    if (unknown) return fail(unknown);
    const hid = lexer.requireField(fields, "hid");
    if (!hid.ok) return fail(hid.err);
    const vid = lexer.requireField(fields, "vid");
    if (!vid.ok) return fail(vid.err);
    const combo = fieldInt(fields, "combo", domain.COMBO_MIN, domain.COMBO_MAX);
    if (!combo.ok) return fail(combo.err);
    const hero = registry.getHero(hid.value);
    if (hero === undefined) return fail("NO_HERO");
    const villain = registry.getVillain(vid.value);
    if (villain === undefined) return fail("NO_VILLAIN");
    if (domain.villainDefeated(villain)) return fail("DEFEATED");
    const cost = domain.comboCost(combo.value);
    if (hero.energy < cost) return fail("LOW_ENERGY");
    if (log.full()) return fail("FULL");
    const energyBefore = hero.energy;
    const hpBefore = villain.hp;
    const damage = domain.strikeDamage(hero.power, hero.agility, combo.value, villain.armor, villain.hp);
    const crit = combo.value >= domain.CRIT_COMBO ? 1 : 0;
    hero.energy = energyBefore - cost;
    hero.strikes += 1;
    hero.totalDamage += damage;
    villain.hp = hpBefore - damage;
    villain.strikes += 1;
    villain.totalDamage += damage;
    log.record(hero.hid, villain.vid, energyBefore, hpBefore, damage);
    const defeated = domain.villainDefeated(villain) ? 1 : 0;
    return pass("OK STRIKE hid=" + hero.hid + " vid=" + villain.vid + " damage=" + damage
      + " hp=" + villain.hp + " crit=" + crit + " defeated=" + defeated);
  }

  function rollback(fields) {
    const unknown = lexer.rejectUnknown(fields, ["n"]);
    if (unknown) return fail(unknown);
    const count = fieldInt(fields, "n", domain.TOPK_MIN, domain.TOPK_MAX);
    if (!count.ok) return fail(count.err);
    const undone = log.rollback(count.value, registry);
    if (undone === null) return fail("NO_HISTORY");
    return pass("OK ROLLBACK n=" + count.value + " remaining=" + log.size());
  }

  return {
    roster: roster,
    summon: summon,
    strike: strike,
    rollback: rollback,
    registry: registry,
    journal: log,
  };
}

module.exports = { createEngine: createEngine, fieldInt: fieldInt };
