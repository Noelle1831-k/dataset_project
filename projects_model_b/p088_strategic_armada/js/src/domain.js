"use strict";
const { CommandError, parseIdentifier, parseIntStrict } = require("./lexer");

const CLASS_FACTORS = { scout: 1, frigate: 2, cruiser: 3, dread: 4 };
const STATUSES = ["ready", "deployed", "destroyed"];
const CAPS = { attack: 300, shield: 300, speed: 80 };
const COST_RATES = { attack: 6, shield: 5, speed: 4 };
const MAX_SHIPS = 64;

function classFactor(cls) {
  return CLASS_FACTORS[cls];
}

function registrationCost(cls, attack, shield, speed) {
  return classFactor(cls) * (attack * 4 + shield * 3 + speed * 2);
}

function createShip(ident, cls, attack, shield, speed) {
  const canonical = parseIdentifier(ident);
  const kind = cls.toLowerCase();
  if (!Object.prototype.hasOwnProperty.call(CLASS_FACTORS, kind)) throw new CommandError("ARG");
  const a = parseIntStrict(attack, 0, CAPS.attack);
  const d = parseIntStrict(shield, 0, CAPS.shield);
  const v = parseIntStrict(speed, 1, CAPS.speed);
  const hull = 80 + d * 2;
  return { ident: canonical, cls: kind, attack: a, shield: d, speed: v,
    hull, max_hull: hull, status: "ready", sector: 0, threat: 0, kills: 0 };
}

function upgradeValue(ship, stat, delta) {
  if (!Object.prototype.hasOwnProperty.call(CAPS, stat)) throw new CommandError("ARG");
  const value = ship[stat] + delta;
  if (value > CAPS[stat]) throw new CommandError("LIMIT");
  return value;
}

function upgradeCost(ship, stat, delta) {
  return classFactor(ship.cls) * delta * COST_RATES[stat];
}

function snapshotShip(ship) {
  return { ...ship };
}

function restoreShip(data) {
  return { ...data };
}

module.exports = { CLASS_FACTORS, STATUSES, CAPS, COST_RATES, MAX_SHIPS, classFactor,
  registrationCost, createShip, upgradeValue, upgradeCost, snapshotShip, restoreShip };
