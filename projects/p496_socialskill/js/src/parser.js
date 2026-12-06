"use strict";

const SKILLS = ["COMM", "EMPATHY", "LISTEN", "CONFLICT"];
const MAX_IDENT = 16;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIdent(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > MAX_IDENT) {
    return false;
  }
  for (let i = 0; i < tok.length; i++) {
    const ch = tok[i];
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (digit || lower || upper || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInt10(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let idx = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    idx = 1;
  }
  if (idx === tok.length) {
    return null;
  }
  while (idx < tok.length) {
    const ch = tok[idx];
    if (ch < "0" || ch > "9") {
      return null;
    }
    idx += 1;
  }
  return Number(tok);
}

function clampRange(value, low, high) {
  if (value === null || value === undefined) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function skillIndex(tok) {
  let idx = 0;
  while (idx < SKILLS.length) {
    if (SKILLS[idx] === tok) {
      return idx;
    }
    idx += 1;
  }
  return -1;
}

function skillName(idx) {
  if (idx < 0 || idx >= SKILLS.length) {
    return "?";
  }
  return SKILLS[idx];
}

function hasArgs(args, need) {
  return args.length === need;
}

function upperCmd(tok) {
  if (tok === undefined || tok === null) {
    return "";
  }
  return tok.toUpperCase();
}

module.exports = {
  SKILLS, tokenize, isIdent, parseInt10, clampRange,
  skillIndex, skillName, hasArgs, upperCmd
};
