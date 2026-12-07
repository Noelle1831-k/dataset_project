"use strict";

const MAX_ID_LEN = 16;
const ALNUM = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
const ID_EXTRA = "_-";
const DIGITS = "0123456789";

function hasOwn(map, key) {
  return Object.prototype.hasOwnProperty.call(map, key);
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isId(text) {
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (const ch of text) {
    if (!ALNUM.includes(ch) && !ID_EXTRA.includes(ch)) {
      return false;
    }
  }
  return true;
}

function parseTokens(tokens) {
  const result = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) {
      return null;
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (key === "" || value === "" || hasOwn(result, key)) {
      return null;
    }
    result[key] = value;
  }
  return result;
}

function toInt(text, low, high) {
  if (!text || text.length > 12) {
    return { ok: false, value: 0 };
  }
  const body = text[0] === "-" ? text.slice(1) : text;
  if (body.length === 0) {
    return { ok: false, value: 0 };
  }
  for (const ch of body) {
    if (!DIGITS.includes(ch)) {
      return { ok: false, value: 0 };
    }
  }
  const value = Number(text);
  if (value < low || value > high) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: value };
}

function pickEnum(text, allowed) {
  return allowed.includes(text) ? text : null;
}

function hasExactKeys(kv, required) {
  const keys = Object.keys(kv);
  if (keys.length !== required.length) {
    return false;
  }
  return required.every((key) => hasOwn(kv, key));
}

function hasOnlyKeys(kv, allowed) {
  return Object.keys(kv).every((key) => allowed.includes(key));
}

module.exports = {
  MAX_ID_LEN: MAX_ID_LEN,
  hasOwn: hasOwn,
  splitLine: splitLine,
  isId: isId,
  parseTokens: parseTokens,
  toInt: toInt,
  pickEnum: pickEnum,
  hasExactKeys: hasExactKeys,
  hasOnlyKeys: hasOnlyKeys,
};
