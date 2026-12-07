// Protocol tokenizer and strict scalar decoders.
"use strict";

function tokenizeLine(line) {
  const stripped = String(line).trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/[ \t]+/);
}

function splitFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) {
      return { fields: null, error: "BAD_ARGS" };
    }
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (key === "" || value === "" || fields[key] !== undefined) {
      return { fields: null, error: "BAD_ARGS" };
    }
    fields[key] = value;
  }
  return { fields, error: null };
}

function parseInteger(value) {
  if (typeof value !== "string") {
    return null;
  }
  let text = value.trim();
  if (text.startsWith("+")) {
    text = text.slice(1);
  }
  if (text === "" || text === "-") {
    return null;
  }
  const digits = text.startsWith("-") ? text.slice(1) : text;
  if (!/^\d+$/.test(digits)) {
    return null;
  }
  const number = Number(text);
  return Number.isSafeInteger(number) ? number : null;
}

function bounded(value, low, high) {
  const number = parseInteger(value);
  if (number === null || number < low || number > high) {
    return null;
  }
  return number;
}

function requireKeys(fields, required, optional = []) {
  if (fields === null || fields === undefined) {
    return false;
  }
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      return false;
    }
  }
  for (const key of required) {
    if (fields[key] === undefined) {
      return false;
    }
  }
  return true;
}

function validToken(text, limit, extra = "") {
  if (typeof text !== "string" || text.length < 1 || text.length > limit) {
    return false;
  }
  const escaped = extra.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
  return new RegExp("^[A-Za-z0-9_" + escaped + "-]+$").test(text);
}

module.exports = { tokenizeLine, splitFields, parseInteger, bounded, requireKeys, validToken };
