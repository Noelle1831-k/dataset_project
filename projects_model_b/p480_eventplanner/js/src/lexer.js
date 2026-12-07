"use strict";

const MAX_ID_LEN = 15;
const MAX_NUM_LEN = 9;
const SPACE_CHARS = "\\u0009-\\u000d\\u001c-\\u001f\\u0020\\u0085\\u00a0"
  + "\\u1680\\u2000-\\u200a\\u2028\\u2029\\u202f\\u205f\\u3000";
const TRIM_SPACE = new RegExp("^[" + SPACE_CHARS + "]+|[" + SPACE_CHARS + "]+$", "g");
const SPLIT_SPACE = new RegExp("[" + SPACE_CHARS + "]+");
const ID_PATTERN = new RegExp("^[A-Za-z0-9]{1," + MAX_ID_LEN + "}$");

function splitTokens(line) {
  const trimmed = line.replace(TRIM_SPACE, "");
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(SPLIT_SPACE).filter((token) => token.length > 0);
}

function parseKeyValues(tokens) {
  const values = new Map();
  for (const token of tokens) {
    const equalsAt = token.indexOf("=");
    if (equalsAt < 0) {
      return { values: new Map(), error: "ERR ARG" };
    }
    const key = token.slice(0, equalsAt);
    const raw = token.slice(equalsAt + 1);
    if (key.length === 0 || raw.length === 0 || values.has(key)) {
      return { values: new Map(), error: "ERR ARG" };
    }
    values.set(key, raw);
  }
  return { values, error: null };
}

function checkKeys(values, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of values.keys()) {
    if (!allowed.has(key)) {
      return "ERR ARG";
    }
  }
  for (const key of required) {
    if (!values.has(key)) {
      return "ERR ARG";
    }
  }
  return null;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || text.length === 0 || text.length > MAX_NUM_LEN) {
    return { value: 0, error: "ERR TYPE" };
  }
  if (!/^[0-9]+$/.test(text)) {
    return { value: 0, error: "ERR TYPE" };
  }
  const value = Number(text);
  if (value < low || value > high) {
    return { value: 0, error: "ERR RANGE" };
  }
  return { value, error: null };
}

function decodeId(text) {
  if (typeof text !== "string" || !ID_PATTERN.test(text)) {
    return { value: "", error: "ERR ARG" };
  }
  return { value: text, error: null };
}

function decodeEnum(text, allowed) {
  if (!allowed.includes(text)) {
    return { value: "", error: "ERR TYPE" };
  }
  return { value: text, error: null };
}

function decodeCats(text, categories) {
  if (text === "none") {
    return { value: [], error: null };
  }
  const picked = [];
  for (const part of text.split(",")) {
    if (!categories.includes(part) || picked.includes(part)) {
      return { value: [], error: "ERR ARG" };
    }
    picked.push(part);
  }
  if (picked.length === 0 || picked.length > categories.length) {
    return { value: [], error: "ERR ARG" };
  }
  return { value: picked, error: null };
}

module.exports = {
  MAX_ID_LEN,
  MAX_NUM_LEN,
  splitTokens,
  parseKeyValues,
  checkKeys,
  decodeInt,
  decodeId,
  decodeEnum,
  decodeCats,
};
