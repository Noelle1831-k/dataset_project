"use strict";

const TERRAIN_NAMES = ["PLAIN", "FOREST", "HILL", "MOUNTAIN", "WATER"];
const TERRAIN_DEFENSE = [0, 1, 2, 4, 0];
const NAME_PATTERN = /^[A-Za-z0-9_]{1,15}$/;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body.charAt(0) === "+") {
    body = body.slice(1);
  } else if (body.charAt(0) === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
  }
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return sign * value;
}

function validEmpireName(text) {
  return typeof text === "string" && NAME_PATTERN.test(text);
}

function terrainName(code) {
  if (code < 0 || code >= TERRAIN_NAMES.length) {
    return "PLAIN";
  }
  return TERRAIN_NAMES[code];
}

function defenseBonus(code) {
  if (code < 0 || code >= TERRAIN_DEFENSE.length) {
    return 0;
  }
  return TERRAIN_DEFENSE[code];
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = {
  TERRAIN_NAMES,
  tokenize,
  parseInteger,
  validEmpireName,
  terrainName,
  defenseBonus,
  clamp,
};
