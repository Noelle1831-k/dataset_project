"use strict";

const MAX_INT = 1000000000;
const ID_MAX_LEN = 32;
const KINDS = ["FARM", "MINE", "LUMBER", "QUARRY"];

function isBlank(line) {
  return line.trim() === "";
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  // Strict decimal scan; signs are resolved here so no host quirk leaks in.
  if (typeof text !== "string" || text.length === 0) {
    return { value: 0, ok: false };
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  } else if (text[0] === "+") {
    index = 1;
  }
  if (index >= text.length) {
    return { value: 0, ok: false };
  }
  let value = 0;
  let digits = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return { value: 0, ok: false };
    }
    value = value * 10 + (code - 48);
    if (value > MAX_INT) {
      return { value: 0, ok: false };
    }
    digits += 1;
    index += 1;
  }
  if (digits === 0) {
    return { value: 0, ok: false };
  }
  return { value: sign * value, ok: true };
}

function parseIntCode(text, lo, hi) {
  const parsed = parseInteger(text);
  if (!parsed.ok) {
    return { value: 0, code: "ERR TYPE" };
  }
  if (parsed.value < lo || parsed.value > hi) {
    return { value: 0, code: "ERR RANGE" };
  }
  return { value: parsed.value, code: "" };
}

function validId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > ID_MAX_LEN) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    const digit = code >= 48 && code <= 57;
    if (!lower && !upper && !digit && code !== 95) {
      return false;
    }
  }
  return true;
}

function validKind(text) {
  return KINDS.indexOf(text) >= 0;
}

module.exports = {
  MAX_INT,
  ID_MAX_LEN,
  KINDS,
  isBlank,
  tokenize,
  parseInteger,
  parseIntCode,
  validId,
  validKind,
};
