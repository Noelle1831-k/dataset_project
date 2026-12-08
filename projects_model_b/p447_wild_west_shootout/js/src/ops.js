"use strict";

const {
  AMMO_MAX, BOUNTY_MAX, DEFENSE, DomainError, HP_MAX, STATUS_DOWN,
  buildCombatant, readInt, readText, validateRole, validateWeapon,
} = require("./domain");
const { parseInteger } = require("./lexer");

const WEAPON_BASE = { revolver: 18, shotgun: 30, rifle: 24 };
const DISTANCE_DAMAGE = { near: 4, mid: 0, far: -4 };
const CHANCE_MOD = { near: 0, mid: -1200, far: -2400 };

function checksum(text) {
  let value = 2166136261;
  for (const byte of Buffer.from(text, "utf8")) {
    value = (value ^ byte) >>> 0;
    value = Math.imul(value, 16777619) >>> 0;
  }
  return value;
}

function hitChance(attacker, target, weapon, distance) {
  let weaponMod = { revolver: 400, shotgun: 900, rifle: 1000 }[weapon];
  if (weapon === "shotgun") {
    weaponMod += { near: 900, mid: 0, far: -900 }[distance];
  }
  const chance = attacker.acc + CHANCE_MOD[distance] + weaponMod
    - DEFENSE[target.role] * 50;
  return Math.max(0, Math.min(10000, chance));
}

function shotDamage(attacker, target, weapon, distance) {
  const raw = WEAPON_BASE[weapon] + DISTANCE_DAMAGE[distance]
    - DEFENSE[target.role] + Math.min(6, attacker.kills);
  return Math.max(1, raw);
}

function createOperations(registry, journal) {
  function register(args) {
    const entity = buildCombatant(args);
    if (registry.get(entity.ident) !== null) throw new DomainError("DUP");
    journal.record("REGISTER", registry.snapshot());
    registry.add(entity);
    return entity;
  }

  function engage(args) {
    const attacker = registry.require(readText(args, "id"));
    const target = registry.require(readText(args, "target"));
    if (attacker.ident === target.ident) throw new DomainError("SELF");
    if (attacker.status === STATUS_DOWN || target.status === STATUS_DOWN) {
      throw new DomainError("DOWN");
    }
    const weapon = validateWeapon(readText(args, "weapon"));
    const distance = readText(args, "distance").toLowerCase();
    if (!(distance in CHANCE_MOD)) throw new DomainError("ARG");
    const shots = parseInteger(readText(args, "shots"), 1, 6);
    if (attacker.ammo < shots) throw new DomainError("AMMO");
    journal.record("ENGAGE", registry.snapshot());
    attacker.ammo -= shots;
    const chance = hitChance(attacker, target, weapon, distance);
    let hits = 0;
    let damage = 0;
    for (let index = 0; index < shots; index += 1) {
      const roll = checksum(
        `${attacker.ident}|${target.ident}|${index}|${attacker.ammo}`,
      ) % 10000;
      if (roll < chance) {
        const dealt = shotDamage(attacker, target, weapon, distance);
        target.hp = Math.max(0, target.hp - dealt);
        hits += 1;
        damage += dealt;
      }
    }
    if (target.hp === 0 && target.status === "up") {
      target.status = STATUS_DOWN;
      attacker.kills += 1;
      attacker.bounty += target.bounty;
    }
    return { attacker, target, hits, damage, shots };
  }

  function update(args) {
    const entity = registry.require(readText(args, "id"));
    if (entity.status === STATUS_DOWN) throw new DomainError("DOWN");
    const field = readText(args, "field").toLowerCase();
    const raw = readText(args, "value");
    let value;
    if (field === "hp") value = parseInteger(raw, 1, HP_MAX);
    else if (field === "ammo") value = parseInteger(raw, 0, AMMO_MAX);
    else if (field === "acc") value = parseInteger(raw, 0, 10000);
    else if (field === "bounty") value = parseInteger(raw, 0, BOUNTY_MAX);
    else if (field === "weapon") value = validateWeapon(raw);
    else if (field === "role") value = validateRole(raw);
    else throw new DomainError("ARG");
    journal.record("UPDATE", registry.snapshot());
    entity[field] = value;
    return { entity, field, value };
  }

  function remove(args) {
    const ident = readText(args, "id");
    registry.require(ident);
    journal.record("REMOVE", registry.snapshot());
    return registry.remove(ident);
  }

  function rollback(steps) {
    return journal.rollback(steps, registry);
  }

  return { register, engage, update, remove, rollback };
}

function buildEngine() {
  const { createRegistry } = require("./registry");
  const { createJournal } = require("./journal");
  const registry = createRegistry();
  const journal = createJournal(registry);
  return { registry, journal, operations: createOperations(registry, journal) };
}

module.exports = {
  WEAPON_BASE, DISTANCE_DAMAGE, CHANCE_MOD, checksum, hitChance, shotDamage,
  createOperations, buildEngine,
};
