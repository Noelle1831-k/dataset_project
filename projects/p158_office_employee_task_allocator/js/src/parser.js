"use strict";

const MAX_INT = 1000000000;
const MAX_SKILLS = 8;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length === 0 || tok.length > 10) {
    return null;
  }
  let start = 0;
  if (tok[0] === "-") {
    start = 1;
    if (tok.length === 1) {
      return null;
    }
  }
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isInteger(value) || value < -MAX_INT || value > MAX_INT) {
    return null;
  }
  return value;
}

function isWord(tok, limit) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > limit) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const lower = ch.toLowerCase();
    const upper = ch.toUpperCase();
    if (lower !== upper && lower >= "a" && lower <= "z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseSkills(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length === 0 || tok.length > 140) {
    return null;
  }
  const parts = tok.split(",");
  if (parts.length < 1 || parts.length > MAX_SKILLS) {
    return null;
  }
  const skills = [];
  for (let i = 0; i < parts.length; i += 1) {
    const item = parts[i];
    if (!isWord(item, 16)) {
      return null;
    }
    if (skills.indexOf(item) < 0) {
      skills.push(item);
    }
  }
  return skills;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  MAX_INT,
  MAX_SKILLS,
  tokenize,
  parseInteger,
  isWord,
  parseSkills,
  inRange
};
