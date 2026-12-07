"use strict";

const MAX_FIELDS = 16;
const MAX_LINE_LEN = 4096;

class Fault extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isAlpha(text) {
  if (!text) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!((ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z"))) {
      return false;
    }
  }
  return true;
}

function isDigits(text) {
  if (!text) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!(text[i] >= "0" && text[i] <= "9")) {
      return false;
    }
  }
  return true;
}

function tokenize(line) {
  if (line.length > MAX_LINE_LEN) {
    throw new Fault("SYNTAX");
  }
  const stripped = line.trim();
  if (!stripped || stripped[0] === "#") {
    return [];
  }
  const tokens = stripped.split(/\s+/);
  if (tokens.length > MAX_FIELDS) {
    throw new Fault("SYNTAX");
  }
  return tokens;
}

function commandOf(tokens) {
  const head = tokens[0].toUpperCase();
  if (!isAlpha(head) || head.length > 12) {
    throw new Fault("SYNTAX");
  }
  return head;
}

function fieldMap(tokens) {
  const fields = {};
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    const cut = token.indexOf("=");
    if (cut < 1 || cut === token.length - 1) {
      throw new Fault("SYNTAX");
    }
    const key = token.slice(0, cut).toLowerCase();
    const value = token.slice(cut + 1);
    if (!isAlpha(key) || Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new Fault("SYNTAX");
    }
    fields[key] = value;
  }
  return fields;
}

function rejectUnknown(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw new Fault("SYNTAX");
    }
  }
}

function requireKeys(fields, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new Fault("ARG");
    }
  }
}

function decodeInt(fields, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback === undefined) {
      throw new Fault("ARG");
    }
    return fallback;
  }
  const raw = fields[key];
  const sign = raw[0] === "+" || raw[0] === "-" ? raw.slice(1) : raw;
  if (!isDigits(sign)) {
    throw new Fault("ARG");
  }
  const value = Number(raw);
  if (value < low || value > high) {
    throw new Fault("RANGE");
  }
  return value;
}

function decodeWord(fields, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback === undefined) {
      throw new Fault("ARG");
    }
    return fallback;
  }
  const raw = fields[key].toLowerCase();
  if (!isAlpha(raw) || raw.length < low || raw.length > high) {
    throw new Fault("ARG");
  }
  return raw;
}

function decodeId(fields, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new Fault("ARG");
  }
  const raw = fields[key].toLowerCase();
  if (raw.length < low || raw.length > high || !isAlpha(raw[0])) {
    throw new Fault("ARG");
  }
  for (let i = 1; i < raw.length; i += 1) {
    const ch = raw[i];
    if (!(isAlpha(ch) || (ch >= "0" && ch <= "9"))) {
      throw new Fault("ARG");
    }
  }
  return raw;
}

function decodeChoice(fields, key, allowed, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return fallback;
  }
  const raw = fields[key].toLowerCase();
  if (!allowed.includes(raw)) {
    throw new Fault("ARG");
  }
  return raw;
}

module.exports = {
  Fault,
  tokenize,
  commandOf,
  fieldMap,
  rejectUnknown,
  requireKeys,
  decodeInt,
  decodeWord,
  decodeId,
  decodeChoice,
};
