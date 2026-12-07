"use strict";

const WORD_LIMIT = 16;

function splitTokens(line) {
  return line
    .trim()
    .split(/\s+/)
    .filter((token) => token.length > 0);
}

function splitCommand(tokens) {
  if (tokens.length === 0) {
    return { cmd: "", args: [] };
  }
  return { cmd: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parseInteger(raw, lo, hi, name) {
  if (raw === undefined || !/^[0-9]+$/.test(raw)) {
    return { ok: false, value: 0, error: "int " + name };
  }
  const value = Number.parseInt(raw, 10);
  if (!Number.isFinite(value) || value < lo || value > hi) {
    return { ok: false, value: 0, error: "range " + name };
  }
  return { ok: true, value, error: "" };
}

function parseWord(raw, name, limit) {
  const cap = limit === undefined ? WORD_LIMIT : limit;
  const pattern = new RegExp("^[A-Za-z0-9]{1," + cap + "}$");
  if (raw === undefined || !pattern.test(raw)) {
    return { ok: false, value: "", error: "word " + name };
  }
  return { ok: true, value: raw, error: "" };
}

function parsePairs(tokens, allowed) {
  const values = {};
  const known = new Set(allowed);
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const at = token.indexOf("=");
    if (at < 0) {
      return { values: null, error: "syntax token=" + token };
    }
    const key = token.slice(0, at);
    const raw = token.slice(at + 1);
    if (!known.has(key)) {
      return { values: null, error: "key " + key };
    }
    if (Object.prototype.hasOwnProperty.call(values, key)) {
      return { values: null, error: "dup " + key };
    }
    values[key] = raw;
  }
  return { values, error: "" };
}

function requireKeys(values, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(values, key)) {
      return "missing " + key;
    }
  }
  return "";
}

module.exports = {
  splitTokens,
  splitCommand,
  parseInteger,
  parseWord,
  parsePairs,
  requireKeys,
};
