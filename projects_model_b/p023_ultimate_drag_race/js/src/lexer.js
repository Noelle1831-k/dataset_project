"use strict";

const COMMANDS = [
  "INIT",
  "REGISTER",
  "LOADOUT",
  "RUN",
  "ROLLBACK",
  "LEADERBOARD",
  "EXIT"
];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isKey(text) {
  return /^[a-z][a-z0-9_]*$/.test(text);
}

function isValue(text) {
  return /^[a-z0-9_-]+$/.test(text);
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2) {
      return { fields: null, error: "SYNTAX" };
    }
    const key = parts[0];
    const raw = parts[1];
    if (!isKey(key) || !isValue(raw)) {
      return { fields: null, error: "SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: null, error: "SYNTAX" };
    }
    fields[key] = raw;
  }
  return { fields, error: null };
}

function decodeInt(raw, low, high) {
  if (raw === undefined || raw === null || raw === "") {
    return { value: null, error: "SYNTAX" };
  }
  if (!/^\d+$/.test(raw)) {
    return { value: null, error: "BAD_ARG" };
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) {
    return { value: null, error: "BAD_ARG" };
  }
  return { value, error: null };
}

function decodeId(raw) {
  if (raw === undefined || raw === null) {
    return { value: null, error: "SYNTAX" };
  }
  if (raw.length > 8) {
    return { value: null, error: "BAD_ARG" };
  }
  if (!/^[a-z0-9_]+$/.test(raw)) {
    return { value: null, error: "BAD_ARG" };
  }
  return { value: raw, error: null };
}

function exactKeys(fields, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return "SYNTAX";
    }
  }
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      return "SYNTAX";
    }
  }
  return null;
}

module.exports = { COMMANDS, tokenize, parseFields, decodeInt, decodeId, exactKeys };
