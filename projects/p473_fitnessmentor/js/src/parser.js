"use strict";

const MUSCLES = ["push", "pull", "legs", "core", "cardio"];
const EQUIPS = ["none", "dumbbell", "band", "machine"];
const GOALS = ["strength", "endurance", "weightloss", "mobility"];

const ID_LIMIT = 24;
const NAME_LIMIT = 31;
const NUM_LIMIT = 9;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      out.push(parts[i]);
    }
  }
  return out;
}

function isToken(value, limit) {
  if (value.length === 0 || value.length > limit) {
    return false;
  }
  for (let i = 0; i < value.length; i += 1) {
    const ch = value[i];
    const low = ch.toLowerCase();
    const isAlpha = low >= "a" && low <= "z";
    const isDigit = ch >= "0" && ch <= "9";
    if (!isAlpha && !isDigit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseInteger(token) {
  if (token.length === 0 || token.length > NUM_LIMIT) {
    return null;
  }
  let sign = 1;
  let body = token;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > NUM_LIMIT) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return sign * value;
}

function parseChoice(token, choices) {
  for (let i = 0; i < choices.length; i += 1) {
    if (choices[i] === token) {
      return i;
    }
  }
  return null;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function parseEquipList(token, choices) {
  const parts = token.split(",");
  if (parts.length === 0 || parts.length > 4) {
    return null;
  }
  let mask = 0;
  let noneSeen = false;
  for (let i = 0; i < parts.length; i += 1) {
    const idx = parseChoice(parts[i], choices);
    if (idx === null) {
      return null;
    }
    if (parts[i] === "none") {
      noneSeen = true;
    }
    const bit = 1 << idx;
    if ((mask & bit) !== 0) {
      return null;
    }
    mask |= bit;
  }
  if (noneSeen && parts.length > 1) {
    return null;
  }
  if (noneSeen) {
    return mask;
  }
  return mask | 1;
}

module.exports = {
  MUSCLES,
  EQUIPS,
  GOALS,
  ID_LIMIT,
  NAME_LIMIT,
  tokenize,
  isToken,
  parseInteger,
  parseChoice,
  inRange,
  parseEquipList,
};
