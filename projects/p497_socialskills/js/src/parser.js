"use strict";

const SKILLS = ["communication", "empathy", "listening"];
const SKILL_COUNT = 3;
const UID_MAX = 16;
const NAME_MAX = 20;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isUid(tok) {
  if (tok.length < 1 || tok.length > UID_MAX) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(tok);
}

function isName(tok) {
  if (tok.length < 1 || tok.length > NAME_MAX) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(tok);
}

function skillIndex(tok) {
  return SKILLS.indexOf(tok);
}

function parseInteger(tok) {
  let start = 0;
  if (tok.length > 0 && (tok[0] === "-" || tok[0] === "+")) {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let pos = start; pos < tok.length; pos += 1) {
    const ch = tok[pos];
    if (ch < "0" || ch > "9") {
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
  if (value === null) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  SKILLS,
  SKILL_COUNT,
  tokenize,
  isUid,
  isName,
  skillIndex,
  parseInteger,
  inRange,
};
