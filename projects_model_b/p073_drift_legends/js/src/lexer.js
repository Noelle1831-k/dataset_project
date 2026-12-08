"use strict";

function splitLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) {
    return { command: null, tokens: [] };
  }
  return { command: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) {
      return null;
    }
    const key = token.slice(0, at);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return null;
    }
    fields[key] = token.slice(at + 1);
  }
  return fields;
}

function requireFields(fields, wanted) {
  if (fields === null || fields === undefined) {
    return "ARG";
  }
  const keys = Object.keys(fields);
  if (keys.length !== wanted.length) {
    return "ARG";
  }
  for (const key of wanted) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return "ARG";
    }
  }
  return null;
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !/^[0-9]+$/.test(raw)) {
    return null;
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseWord(raw, limit = 16) {
  if (typeof raw !== "string" || !/^[A-Za-z0-9_]+$/.test(raw)) {
    return null;
  }
  if (raw.length > limit) {
    return null;
  }
  return raw;
}

module.exports = { splitLine, parseFields, requireFields, parseInteger, parseWord };
