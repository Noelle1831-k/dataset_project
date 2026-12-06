"use strict";

const MUSCLES = ["chest", "back", "legs", "shoulders", "arms", "core"];
const LEVELS = { beginner: 1, intermediate: 2, advanced: 3 };
const LEVEL_CAP = { 1: 2, 2: 3, 3: 5 };
const EQUIPS = { none: 0, dumbbell: 1, barbell: 2, machine: 3 };
const GOALS = ["loss", "gain", "endurance"];
const ID_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_-";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const out = [];
  let i = 0;
  while (i < parts.length) {
    if (parts[i].length > 0) {
      out.push(parts[i]);
    }
    i += 1;
  }
  return out;
}

function parseIntStrict(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let start = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isFinite(value)) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function validId(text) {
  if (!text || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (ID_CHARS.indexOf(text[i]) < 0) {
      return false;
    }
  }
  return true;
}

function parseMuscle(text) {
  if (text === undefined || text === null) {
    return null;
  }
  return MUSCLES.indexOf(text) >= 0 ? text : null;
}

function parseLevel(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const level = LEVELS[text];
  return level === undefined ? null : level;
}

function parseEquip(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const code = EQUIPS[text];
  return code === undefined ? null : code;
}

function parseGoal(text) {
  if (text === undefined || text === null) {
    return null;
  }
  return GOALS.indexOf(text) >= 0 ? text : null;
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  MUSCLES, LEVELS, LEVEL_CAP, EQUIPS, GOALS,
  tokenize, parseIntStrict, inRange, validId,
  parseMuscle, parseLevel, parseEquip, parseGoal, arity
};
