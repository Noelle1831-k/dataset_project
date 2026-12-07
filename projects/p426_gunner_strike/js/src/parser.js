"use strict";

const WEAPONS = {
  pistol: { cost: 1, base: 18 },
  smg: { cost: 3, base: 34 },
  cannon: { cost: 6, base: 70 },
};

const RANK_KEYS = { power: "power", armor: "armor", ammo: "ammo_up" };

const COST_TABLE = {
  power: [150, 250, 350],
  armor: [120, 220, 320],
  ammo: [100, 180, 260],
};

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let negative = false;
  if (text.charAt(0) === "+" || text.charAt(0) === "-") {
    negative = text.charAt(0) === "-";
    body = text.slice(1);
  }
  if (body === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 1000000000) {
      return null;
    }
  }
  return negative ? -value : value;
}

function parseId(text) {
  if (text === undefined || text === null) {
    return null;
  }
  if (text.length < 1 || text.length > 12) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (ID_CHARS.indexOf(text.charAt(i)) < 0) {
      return null;
    }
  }
  return text;
}

function weaponSpec(name) {
  if (!Object.prototype.hasOwnProperty.call(WEAPONS, name)) {
    return null;
  }
  return WEAPONS[name];
}

function abilityKey(name) {
  if (!Object.prototype.hasOwnProperty.call(RANK_KEYS, name)) {
    return null;
  }
  return RANK_KEYS[name];
}

function upgradeCost(name, rank) {
  return COST_TABLE[name][rank];
}

module.exports = {
  tokenize,
  parseIntStrict,
  parseId,
  weaponSpec,
  abilityKey,
  upgradeCost,
};
