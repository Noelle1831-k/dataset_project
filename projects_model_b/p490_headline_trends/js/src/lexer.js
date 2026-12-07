"use strict";

const ERR_SYNTAX = "SYNTAX";
const ERR_BAD_ARG = "BAD_ARG";

const CATEGORIES = ["politics", "business", "tech", "sports", "science", "culture"];
const SENT_OPS = ["lt", "le", "eq", "ne", "ge", "gt"];
const ORDERS = ["heat", "reads", "sent", "id"];
const INT_RE = /^[+-]?[0-9]+$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter((tok) => tok.length > 0);
  if (parts.length === 0) return { verb: null, fields: [] };
  const verb = parts[0].toUpperCase();
  const fields = [];
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    const eq = token.indexOf("=");
    if (eq < 0) {
      fields.push({ key: token, value: null });
      continue;
    }
    fields.push({ key: token.slice(0, eq).toLowerCase(), value: token.slice(eq + 1) });
  }
  return { verb, fields };
}

function collect(fields) {
  const out = {};
  for (const item of fields) {
    if (item.key === "" || item.value === null) return { fields: null, error: ERR_SYNTAX };
    if (Object.prototype.hasOwnProperty.call(out, item.key)) {
      return { fields: null, error: ERR_SYNTAX };
    }
    out[item.key] = item.value;
  }
  return { fields: out, error: null };
}

function decodeInt(raw) {
  if (raw === null || raw === undefined || raw === "") return { value: 0, error: ERR_BAD_ARG };
  if (!INT_RE.test(raw)) return { value: 0, error: ERR_BAD_ARG };
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value)) return { value: 0, error: ERR_BAD_ARG };
  return { value, error: null };
}

function decodeBounded(raw, low, high) {
  const decoded = decodeInt(raw);
  if (decoded.error) return decoded;
  if (decoded.value < low || decoded.value > high) return { value: 0, error: ERR_BAD_ARG };
  return decoded;
}

function decodeCategory(raw) {
  if (raw === null || raw === undefined) return { value: "", error: ERR_BAD_ARG };
  const text = raw.toLowerCase();
  if (CATEGORIES.indexOf(text) < 0) return { value: "", error: ERR_BAD_ARG };
  return { value: text, error: null };
}

function decodeChoice(raw, allowed) {
  if (raw === null || raw === undefined) return { value: "", error: ERR_BAD_ARG };
  const text = raw.toLowerCase();
  if (allowed.indexOf(text) < 0) return { value: "", error: ERR_BAD_ARG };
  return { value: text, error: null };
}

function requireKeys(fields, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) return ERR_SYNTAX;
  }
  return null;
}

module.exports = {
  ERR_SYNTAX,
  ERR_BAD_ARG,
  CATEGORIES,
  SENT_OPS,
  ORDERS,
  tokenize,
  collect,
  decodeInt,
  decodeBounded,
  decodeCategory,
  decodeChoice,
  requireKeys
};
