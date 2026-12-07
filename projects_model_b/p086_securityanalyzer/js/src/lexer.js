"use strict";

const MAX_TOKEN = 64;
const INT_LIMIT = 9;

function splitTokens(line) {
  const trimmed = line.trim();
  return trimmed.length ? trimmed.split(/\s+/) : [];
}

function decodeInt(raw) {
  if (typeof raw !== "string" || raw.length === 0 || raw.length > INT_LIMIT) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(raw)) {
    return null;
  }
  const value = parseInt(raw, 10);
  return Number.isSafeInteger(value) ? value : null;
}

function rangeCode(value, low, high) {
  return value < low || value > high ? "RANGE" : null;
}

function decodeWord(raw, limit) {
  const max = limit === undefined ? MAX_TOKEN : limit;
  if (typeof raw !== "string" || raw.length === 0 || raw.length > max) {
    return null;
  }
  return /^[A-Za-z0-9_.:-]+$/.test(raw) ? raw : null;
}

function decodeUpper(raw, choices) {
  if (typeof raw !== "string" || raw.length === 0 || raw.length > 8) {
    return null;
  }
  const value = raw.toUpperCase();
  return choices.indexOf(value) >= 0 ? value : null;
}

function parseLine(line) {
  const tokens = splitTokens(line);
  if (!tokens.length) {
    return { ok: false, code: "SYNTAX" };
  }
  const command = tokens[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    return { ok: false, code: "SYNTAX" };
  }
  const fields = Object.create(null);
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    const eq = token.indexOf("=");
    if (eq < 0 || token.indexOf("=", eq + 1) >= 0) {
      return { ok: false, code: "SYNTAX" };
    }
    const key = token.slice(0, eq).toLowerCase();
    const raw = token.slice(eq + 1);
    if (!key || !raw || Object.prototype.hasOwnProperty.call(fields, key)) {
      return { ok: false, code: "SYNTAX" };
    }
    fields[key] = raw;
  }
  return { ok: true, command, fields };
}

module.exports = {
  MAX_TOKEN,
  splitTokens,
  decodeInt,
  decodeWord,
  decodeUpper,
  rangeCode,
  parseLine,
};
