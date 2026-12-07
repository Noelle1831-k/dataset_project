"use strict";

const ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-";

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { parsed: null, error: null };
  }
  const command = parts[0];
  const pairs = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=") || equals === token.length - 1) {
      return { parsed: null, error: "SYNTAX" };
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!/^[A-Za-z][A-Za-z_]*$/.test(key)) {
      return { parsed: null, error: "SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { parsed: null, error: "SYNTAX" };
    }
    pairs[key] = value;
  }
  return { parsed: { command, pairs }, error: null };
}

function parseInteger(raw) {
  if (typeof raw !== "string" || !/^-?\d+$/.test(raw)) {
    return { value: null, error: "TYPE" };
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) {
    return { value: null, error: "TYPE" };
  }
  return { value, error: null };
}

function parseId(raw) {
  if (typeof raw !== "string" || raw.length < 1 || raw.length > 24) {
    return { value: null, error: "SYNTAX" };
  }
  for (let index = 0; index < raw.length; index += 1) {
    if (ID_CHARS.indexOf(raw[index]) < 0) {
      return { value: null, error: "SYNTAX" };
    }
  }
  return { value: raw, error: null };
}

function parseEnum(raw, choices) {
  const value = String(raw).toUpperCase();
  if (choices.indexOf(value) < 0) {
    return { value: null, error: "VALUE" };
  }
  return { value, error: null };
}

function rejectUnknown(pairs, allowed) {
  const keys = Object.keys(pairs);
  for (let index = 0; index < keys.length; index += 1) {
    if (allowed.indexOf(keys[index]) < 0) {
      return "FIELD";
    }
  }
  return null;
}

function requireKeys(pairs, required) {
  for (let index = 0; index < required.length; index += 1) {
    if (!Object.prototype.hasOwnProperty.call(pairs, required[index])) {
      return "ARG";
    }
  }
  return null;
}

function parseBounded(pairs, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (fallback === undefined) {
      return { value: null, error: "ARG" };
    }
    return { value: fallback, error: null };
  }
  const decoded = parseInteger(pairs[key]);
  if (decoded.error !== null) {
    return decoded;
  }
  if (decoded.value < low || decoded.value > high) {
    return { value: null, error: "RANGE" };
  }
  return decoded;
}

module.exports = {
  tokenize,
  parseInteger,
  parseId,
  parseEnum,
  rejectUnknown,
  requireKeys,
  parseBounded,
};
