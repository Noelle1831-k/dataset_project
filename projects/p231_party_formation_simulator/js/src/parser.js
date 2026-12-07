"use strict";

const ROLES = ["TANK", "HEALER", "DPS", "CASTER", "SUPPORT"];
const METRICS = ["atk", "defn", "util", "total"];
const FIELDS = ["atk", "defn", "util", "role", "name"];
const STAT_MIN = 0;
const STAT_MAX = 999;
const ID_MAX = 12;
const NAME_MAX = 16;
const K_MIN = 1;
const K_MAX = 5;
const MAX_HEROES = 12;
const INT_LIMIT = 1000000;

function tokenize(line) {
  const raw = line.trim().split(/\s+/);
  const tokens = [];
  for (let i = 0; i < raw.length; i += 1) {
    if (raw[i].length > 0) {
      tokens.push(raw[i]);
    }
  }
  return tokens;
}

function parseInteger(token) {
  if (!token || token.length === 0) {
    return { ok: false, value: 0 };
  }
  let sign = 1;
  let body = token;
  const first = body[0];
  if (first === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (first === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_LIMIT) {
      return { ok: false, value: 0 };
    }
  }
  return { ok: true, value: sign * value };
}

function validId(token) {
  if (token.length < 1 || token.length > ID_MAX) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const isDigit = ch >= "0" && ch <= "9";
    const isUpper = ch >= "A" && ch <= "Z";
    const isLower = ch >= "a" && ch <= "z";
    if (!(isDigit || isUpper || isLower || ch === "_")) {
      return false;
    }
  }
  return true;
}

function validName(token) {
  if (token.length < 1 || token.length > NAME_MAX) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function validRole(token) {
  let found = false;
  for (let i = 0; i < ROLES.length; i += 1) {
    if (ROLES[i] === token) {
      found = true;
      break;
    }
  }
  return found;
}

function roleIndex(token) {
  for (let i = 0; i < ROLES.length; i += 1) {
    if (ROLES[i] === token) {
      return i;
    }
  }
  return -1;
}

function validMetric(token) {
  return METRICS.indexOf(token) >= 0;
}

function validField(token) {
  return FIELDS.indexOf(token) >= 0;
}

function statOk(value) {
  if (value < STAT_MIN || value > STAT_MAX) {
    return false;
  }
  return true;
}

module.exports = {
  ROLES, METRICS, FIELDS, STAT_MIN, STAT_MAX, ID_MAX, NAME_MAX,
  K_MIN, K_MAX, MAX_HEROES, tokenize, parseInteger, validId, validName,
  validRole, roleIndex, validMetric, validField, statOk
};
