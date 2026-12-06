"use strict";

const CATEGORIES = ["greeting", "dining", "transport", "shopping", "emergency", "custom"];
const GOALS = ["travel", "fluency", "business", "exam"];
const FIELDS = ["cat", "level", "mastery", "text"];
const MAX_TEXT = 32;
const MAX_IDENT = 24;

function isDigit(ch) {
  const code = ch.charCodeAt(0);
  return code >= 48 && code <= 57;
}

function isAlpha(ch) {
  const code = ch.charCodeAt(0);
  if (code >= 97 && code <= 122) {
    return true;
  }
  return code >= 65 && code <= 90;
}

function isIdent(tok) {
  if (tok.length === 0 || tok.length > MAX_IDENT) {
    return false;
  }
  if (!isAlpha(tok.charAt(0)) && !isDigit(tok.charAt(0))) {
    return false;
  }
  let i = 1;
  while (i < tok.length) {
    const ch = tok.charAt(i);
    if (isAlpha(ch) || isDigit(ch) || ch === "_" || ch === "-") {
      i += 1;
      continue;
    }
    return false;
  }
  return true;
}

function isText(tok) {
  if (tok.length === 0 || tok.length > MAX_TEXT) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok.charAt(i);
    if (isAlpha(ch) || isDigit(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInteger(tok) {
  if (tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok.charAt(0) === "+" || tok.charAt(0) === "-") {
    start = 1;
  }
  if (start === tok.length) {
    return null;
  }
  let cursor = start;
  while (cursor < tok.length) {
    if (!isDigit(tok.charAt(cursor))) {
      return null;
    }
    cursor += 1;
  }
  const value = Number(tok);
  if (!Number.isInteger(value)) {
    return null;
  }
  if (value < -2147483648 || value > 2147483647) {
    return null;
  }
  return value;
}

function parseFromList(list, tok) {
  for (let i = 0; i < list.length; i += 1) {
    if (list[i] === tok) {
      return list[i];
    }
  }
  return null;
}

function parseCategory(tok) {
  return parseFromList(CATEGORIES, tok);
}

function parseGoal(tok) {
  return parseFromList(GOALS, tok);
}

function parseField(tok) {
  return parseFromList(FIELDS, tok);
}

function parseLevel(tok) {
  const value = parseInteger(tok);
  if (value === null || value < 1 || value > 5) {
    return null;
  }
  return value;
}

function parseMastery(tok) {
  const value = parseInteger(tok);
  if (value === null || value < 0 || value > 100) {
    return null;
  }
  return value;
}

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

module.exports = {
  CATEGORIES,
  GOALS,
  FIELDS,
  MAX_TEXT,
  MAX_IDENT,
  isDigit,
  isAlpha,
  isIdent,
  isText,
  parseInteger,
  parseCategory,
  parseGoal,
  parseField,
  parseLevel,
  parseMastery,
  tokenize,
};
