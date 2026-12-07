"use strict";

const ROLES = ["tank", "healer", "dps", "support", "control"];
const ROLE_BONUS = { tank: 5, healer: 7, dps: 3, support: 4, control: 6 };
const ALNUM = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null) {
    return null;
  }
  const text = token.trim();
  if (text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "-" || text[0] === "+") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < -2147483648 || value > 2147483647) {
    return null;
  }
  return value;
}

function validToken(token, limit) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > limit) {
    return false;
  }
  for (const char of token) {
    if (ALNUM.indexOf(char) < 0) {
      return false;
    }
  }
  return true;
}

function validRole(token) {
  if (token === undefined || token === null) {
    return null;
  }
  const lowered = token.toLowerCase();
  for (const role of ROLES) {
    if (role === lowered) {
      return role;
    }
  }
  return null;
}

function inRange(value, low, high) {
  if (value === null) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  ROLES,
  ROLE_BONUS,
  tokenize,
  parseInteger,
  validToken,
  validRole,
  inRange,
};
