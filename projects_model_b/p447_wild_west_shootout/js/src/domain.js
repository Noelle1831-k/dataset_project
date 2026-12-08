"use strict";

const ROLES = ["cowboy", "outlaw", "deputy", "townsfolk"];
const WEAPONS = ["revolver", "shotgun", "rifle"];
const DISTANCES = ["near", "mid", "far"];
const STATUS_UP = "up";
const STATUS_DOWN = "down";
const HP_MAX = 200;
const AMMO_MAX = 50;
const ACC_MAX = 10000;
const BOUNTY_MAX = 1000000;
const DEFENSE = { cowboy: 2, outlaw: 1, deputy: 4, townsfolk: 0 };

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createCombatant(fields) {
  return {
    ident: fields.ident,
    name: fields.name,
    role: fields.role,
    hp: fields.hp,
    ammo: fields.ammo,
    acc: fields.acc,
    bounty: fields.bounty,
    weapon: fields.weapon || "revolver",
    kills: 0,
    status: STATUS_UP,
  };
}

function scoreOf(entity) {
  return Math.floor(entity.bounty / 10) + entity.kills * 100
    + entity.hp * 2 + entity.ammo * 3 + Math.floor(entity.acc / 100);
}

function cloneCombatant(entity) {
  return {
    ident: entity.ident, name: entity.name, role: entity.role,
    hp: entity.hp, ammo: entity.ammo, acc: entity.acc,
    bounty: entity.bounty, weapon: entity.weapon,
    kills: entity.kills, status: entity.status,
  };
}

function readText(args, key) {
  const value = args[key] || "";
  if (!value) throw new DomainError("ARG");
  return value;
}

function readInt(args, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (fallback === undefined) throw new DomainError("ARG");
    return fallback;
  }
  const text = args[key];
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (!/^[0-9]+$/.test(body)) throw new DomainError("ARG");
  const value = Number(text);
  if (value < low || value > high) throw new DomainError("RANGE");
  return value;
}

function normalizeIdent(value) {
  if (value.length < 1 || value.length > 16) return null;
  if (!/^[A-Za-z][A-Za-z0-9_-]*$/.test(value)) return null;
  return value.toLowerCase();
}

function buildCombatant(args) {
  const ident = normalizeIdent(readText(args, "id"));
  if (!ident) throw new DomainError("ARG");
  const name = readText(args, "name");
  if (name.length > 24 || !/^[A-Za-z0-9_-]+$/.test(name)) {
    throw new DomainError("ARG");
  }
  const role = readText(args, "role").toLowerCase();
  if (!ROLES.includes(role)) throw new DomainError("ROLE");
  const weapon = (args.weapon || "revolver").toLowerCase();
  if (!WEAPONS.includes(weapon)) throw new DomainError("WEAPON");
  return createCombatant({
    ident, name, role,
    hp: readInt(args, "hp", 1, HP_MAX),
    ammo: readInt(args, "ammo", 0, AMMO_MAX),
    acc: readInt(args, "acc", 0, ACC_MAX),
    bounty: readInt(args, "bounty", 0, BOUNTY_MAX),
    weapon,
  });
}

function validateRole(role) {
  const value = role.toLowerCase();
  if (!ROLES.includes(value)) throw new DomainError("ROLE");
  return value;
}

function validateWeapon(weapon) {
  const value = weapon.toLowerCase();
  if (!WEAPONS.includes(value)) throw new DomainError("WEAPON");
  return value;
}

module.exports = {
  ROLES, WEAPONS, DISTANCES, STATUS_UP, STATUS_DOWN, HP_MAX, AMMO_MAX,
  ACC_MAX, BOUNTY_MAX, DEFENSE, DomainError, createCombatant, scoreOf,
  cloneCombatant, readText, readInt, normalizeIdent, buildCombatant,
  validateRole, validateWeapon,
};
