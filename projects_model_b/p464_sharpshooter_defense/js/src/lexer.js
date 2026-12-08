"use strict";

const ID_PATTERN = /^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/;
const INT_PATTERN = /^[+-]?[0-9]+$/;
const RIFLES = ["M24", "AWM", "BARRETT"];

function splitTokens(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (!INT_PATTERN.test(text)) {
    return { ok: false, value: 0, error: "BAD_ARG" };
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { ok: false, value: 0, error: "BAD_ARG" };
  }
  return { ok: true, value: value, error: "" };
}

function parseId(text) {
  if (!ID_PATTERN.test(text)) {
    return { ok: false, value: "", error: "BAD_ID" };
  }
  return { ok: true, value: text, error: "" };
}

function parseRifle(text) {
  if (!RIFLES.includes(text)) {
    return { ok: false, value: "", error: "BAD_RIFLE" };
  }
  return { ok: true, value: text, error: "" };
}

module.exports = { splitTokens, parseInteger, parseId, parseRifle };
