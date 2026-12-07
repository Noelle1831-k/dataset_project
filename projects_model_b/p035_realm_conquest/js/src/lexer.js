"use strict";
const MAX_INT = 1000000;
const TERRAINS = ["plain", "forest", "hills", "marsh"];
const SORTS = ["id", "troops", "terrain", "realm"];
const STATUSES = ["home", "destroyed"];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parsePairs(parts) {
  const args = {};
  for (const token of parts) {
    const at = token.indexOf("=");
    if (at <= 0 || at !== token.lastIndexOf("=") || at === token.length - 1) {
      return null;
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return null;
    }
    args[key] = value;
  }
  return args;
}

function parseIntToken(value) {
  if (typeof value !== "string" || !/^[0-9]{1,9}$/.test(value)) {
    return null;
  }
  const number = Number.parseInt(value, 10);
  return number > MAX_INT ? null : number;
}

function parseName(value) {
  if (typeof value !== "string" || value.length === 0 || value.length > 16) {
    return null;
  }
  if (!/^[a-z0-9][a-z0-9_-]*$/.test(value)) {
    return null;
  }
  return value;
}

function parseTerrain(value) {
  return TERRAINS.includes(value) ? value : null;
}

function parseSort(value) {
  return SORTS.includes(value) ? value : null;
}

function parseStatus(value) {
  return STATUSES.includes(value) ? value : null;
}

function accepts(args, allowed, required) {
  const keys = Object.keys(args);
  for (const key of required) {
    if (!keys.includes(key)) {
      return false;
    }
  }
  return keys.every((key) => allowed.includes(key));
}

module.exports = {
  MAX_INT, TERRAINS, SORTS, STATUSES, tokenize, parsePairs, parseIntToken,
  parseName, parseTerrain, parseSort, parseStatus, accepts,
};
