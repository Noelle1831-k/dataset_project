"use strict";

const CLASSES = ["interceptor", "bomber", "stealth"];
const STAT_FIELDS = ["atk", "def", "speed"];
const QUERY_FIELDS = ["atk", "def", "speed", "power", "missions", "kills", "damage"];
const OPS = ["lt", "le", "eq", "ge", "gt", "ne"];
const MAX_STAT = 200;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function parseInteger(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "+") {
    body = body.slice(1);
  } else if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 12) {
    return null;
  }
  for (const ch of body) {
    if (!isDigit(ch)) {
      return null;
    }
  }
  const value = sign * parseInt(body, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isWordChar(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return isDigit(ch) || ch === "_" || ch === "-";
}

function parseWord(text, limit) {
  if (text === undefined || text === null || text.length === 0 || text.length > limit) {
    return null;
  }
  for (const ch of text) {
    if (!isWordChar(ch)) {
      return null;
    }
  }
  return text;
}

function parseChoice(text, choices) {
  if (text === undefined || text === null) {
    return null;
  }
  for (const item of choices) {
    if (text === item) {
      return item;
    }
  }
  return null;
}

function validClass(text) {
  return parseChoice(text, CLASSES);
}

function validStatField(text) {
  if (parseChoice(text, STAT_FIELDS) === null) {
    return null;
  }
  return text;
}

function validQueryField(text) {
  if (parseChoice(text, QUERY_FIELDS) === null) {
    return null;
  }
  return text;
}

function validOp(text) {
  if (parseChoice(text, OPS) === null) {
    return null;
  }
  return text;
}

function compare(left, op, right) {
  if (op === "lt") {
    return left < right;
  } else if (op === "le") {
    return left <= right;
  } else if (op === "eq") {
    return left === right;
  } else if (op === "ge") {
    return left >= right;
  } else if (op === "gt") {
    return left > right;
  }
  return left !== right;
}

module.exports = {
  CLASSES,
  MAX_STAT,
  tokenize,
  parseInteger,
  parseWord,
  validClass,
  validStatField,
  validQueryField,
  validOp,
  compare,
};
