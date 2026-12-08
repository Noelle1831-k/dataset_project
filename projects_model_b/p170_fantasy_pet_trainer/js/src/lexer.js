"use strict";

/** Token decoding helpers for the deterministic trainer protocol. */

const MAX_TOKENS = 16;
const MAX_TOKEN_LEN = 64;
const ID_PATTERN = /^[a-z0-9_]{1,16}$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  if (parts.length === 0 || parts.length > MAX_TOKENS) {
    return null;
  }
  if (parts.some((part) => part.length > MAX_TOKEN_LEN)) {
    return null;
  }
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseInteger(raw) {
  if (typeof raw !== "string" || !/^[+-]?\d+$/.test(raw)) {
    return { ok: false, value: 0 };
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value)) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value };
}

function validId(raw) {
  return typeof raw === "string" && ID_PATTERN.test(raw);
}

function speciesCode(raw) {
  if (raw === "dragon") return 0;
  if (raw === "unicorn") return 1;
  if (raw === "phoenix") return 2;
  return -1;
}

function skillCode(raw) {
  if (raw === "power") return 0;
  if (raw === "speed") return 1;
  if (raw === "bond") return 2;
  return -1;
}

module.exports = { tokenize, parseInteger, validId, speciesCode, skillCode };
