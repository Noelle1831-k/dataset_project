"use strict";
// Token decoding and bounded argument validation for the campaign protocol.
const STOP_WORDS = new Set(["EXIT", "QUIT"]);
const SPECS = {
  INIT: { required: ["regions", "gold", "troops"], optional: ["capacity"] },
  MARCH: { required: ["region", "troops"], optional: [] },
  RECRUIT: { required: ["troops"], optional: [] },
  ROLLBACK: { required: ["steps"], optional: [] },
  FILTER: { required: [], optional: ["terrain", "owner", "min_value", "max_defense", "sort", "order", "top"] },
  REPORT: { required: [], optional: [] },
};

function parseIntStrict(text) {
  if (!/^[+-]?\d+$/.test(text)) return null;
  const value = Number(text);
  return Number.isFinite(value) ? value : null;
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0] === "" || parts[1] === "") {
      return { fields: null, err: "ERR SYNTAX" };
    }
    const key = parts[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: null, err: "ERR ARG_DUP" };
    }
    fields[key] = parts[1];
  }
  return { fields, err: null };
}

function decodeLine(line) {
  const tokens = line.trim().split(/\s+/).filter(Boolean);
  if (tokens.length === 0) return { command: null, fields: null, err: null };
  const command = tokens[0].toUpperCase();
  const spec = SPECS[command];
  if (spec === undefined) return { command, fields: null, err: "ERR CMD" };
  const parsed = parseFields(tokens.slice(1));
  if (parsed.err !== null) return { command: null, fields: null, err: parsed.err };
  for (const key of Object.keys(parsed.fields)) {
    if (!spec.required.includes(key) && !spec.optional.includes(key)) {
      return { command: null, fields: null, err: "ERR ARG_KEY" };
    }
  }
  for (const key of spec.required) {
    if (!(key in parsed.fields)) return { command: null, fields: null, err: "ERR ARG_MISSING" };
  }
  return { command, fields: parsed.fields, err: null };
}

function intField(fields, key, fallback, low, high) {
  if (!(key in fields)) return { value: fallback, err: null };
  const value = parseIntStrict(fields[key]);
  if (value === null) return { value: null, err: "ERR ARG_TYPE" };
  if (value < low || value > high) return { value: null, err: "ERR ARG_RANGE" };
  return { value, err: null };
}

function enumField(fields, key, fallback, allowed) {
  const raw = (key in fields) ? fields[key] : fallback;
  const value = raw.toLowerCase();
  if (!allowed.includes(value)) return { value: null, err: "ERR ARG_VALUE" };
  return { value, err: null };
}

module.exports = { STOP_WORDS, parseIntStrict, decodeLine, intField, enumField };
