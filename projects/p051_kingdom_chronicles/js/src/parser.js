"use strict";

const RESOURCE_CAP = 999999;
const MAX_BUILDING = 20;
const MAX_TECH = 5;
const MAX_TURNS = 50;

const BUILDING_COSTS = {
  farm: { gold: 10, wood: 5, stone: 0 },
  mine: { gold: 15, wood: 10, stone: 0 },
  lumberyard: { gold: 12, wood: 8, stone: 0 },
  barracks: { gold: 20, wood: 15, stone: 5 },
  wall: { gold: 25, wood: 5, stone: 10 },
};

const UNIT_COSTS = {
  infantry: { gold: 5, food: 3, wood: 0 },
  archer: { gold: 8, food: 4, wood: 2 },
  cavalry: { gold: 12, food: 6, wood: 4 },
};

const TECH_NAMES = ["agriculture", "metallurgy", "logistics"];
const UNIT_NAMES = ["infantry", "archer", "cavalry"];
const BUILDING_NAMES = ["farm", "mine", "lumberyard", "barracks", "wall"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function keyword(text) {
  return text.toLowerCase();
}

function validId(text) {
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  const first = text[0];
  const letter = (first >= "A" && first <= "Z") || (first >= "a" && first <= "z");
  if (!letter) {
    return false;
  }
  for (let i = 1; i < text.length; i += 1) {
    const ch = text[i];
    const digit = ch >= "0" && ch <= "9";
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    if (!digit && !upper && !lower && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (!text) {
    return { ok: false, value: 0 };
  }
  let body = text;
  let negate = false;
  if (body[0] === "+" || body[0] === "-") {
    negate = body[0] === "-";
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 9) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return { ok: true, value: negate ? -value : value };
}

function err(code) {
  return "ERR " + code;
}

function bump(value, gain) {
  const total = value + gain;
  return total > RESOURCE_CAP ? RESOURCE_CAP : total;
}

function intInRange(text, low, high) {
  const parsed = parseInteger(text);
  if (!parsed.ok) {
    return { status: "BAD_ARG", value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { status: "ARG_RANGE", value: 0 };
  }
  return { status: "OK", value: parsed.value };
}

module.exports = {
  RESOURCE_CAP, MAX_BUILDING, MAX_TECH, MAX_TURNS, BUILDING_COSTS, UNIT_COSTS,
  TECH_NAMES, UNIT_NAMES, BUILDING_NAMES, tokenize, keyword, validId,
  parseInteger, err, bump, intInRange,
};
