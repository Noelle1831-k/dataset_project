"use strict";

const INT_RE = /^[+-]?[0-9]+$/;
const ID_RE = /^[A-Za-z0-9][A-Za-z0-9_-]{0,23}$/;
const MAX_FIELDS = 20;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return { command: null, tokens: [] };
  }
  const parts = trimmed.split(/\s+/);
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function parseFields(tokens) {
  if (tokens.length > MAX_FIELDS) {
    return { ok: false, error: "ERR SYNTAX too_many_fields" };
  }
  const fields = {};
  for (const token of tokens) {
    const cut = token.indexOf("=");
    if (cut < 1 || cut === token.length - 1) {
      return { ok: false, error: "ERR SYNTAX token=" + token };
    }
    const key = token.slice(0, cut).toLowerCase();
    const value = token.slice(cut + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { ok: false, error: "ERR ARG duplicate=" + key };
    }
    fields[key] = value;
  }
  return { ok: true, fields };
}

function checkAllowed(fields, allowed) {
  const permitted = new Set(allowed);
  for (const key of Object.keys(fields)) {
    if (!permitted.has(key)) {
      return "ERR ARG key=" + key;
    }
  }
  return null;
}

function requireFields(fields, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return "ERR ARG key=" + key;
    }
  }
  return null;
}

function parseInteger(value, key, low, high) {
  if (!INT_RE.test(value)) {
    return { ok: false, error: "ERR TYPE key=" + key };
  }
  const number = Number(value);
  if (!Number.isFinite(number)) {
    return { ok: false, error: "ERR TYPE key=" + key };
  }
  if (number < low || number > high) {
    return { ok: false, error: "ERR RANGE key=" + key };
  }
  return { ok: true, value: number };
}

function parseId(value) {
  if (!ID_RE.test(value)) {
    return { ok: false, error: "ERR ARG key=id" };
  }
  return { ok: true, value };
}

function parseEnum(value, allowed, key) {
  const lowered = value.toLowerCase();
  if (!allowed.includes(lowered)) {
    return { ok: false, error: "ERR TYPE key=" + key };
  }
  return { ok: true, value: lowered };
}

module.exports = {
  splitLine,
  parseFields,
  checkAllowed,
  requireFields,
  parseInteger,
  parseId,
  parseEnum,
};
