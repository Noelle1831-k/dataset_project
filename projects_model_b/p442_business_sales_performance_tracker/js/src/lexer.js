"use strict";
const ID_CHARS = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const stripped = String(line).trim();
  if (/[\x00-\x1f]/.test(stripped)) return null;
  return stripped.length === 0 ? [] : stripped.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^\d+$/.test(text) || text.length > 10) return null;
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function parseIdent(text, limit) {
  if (typeof text !== "string" || text.length < 1 || text.length > limit) return null;
  if (!ID_CHARS.test(text)) return null;
  return text.toUpperCase();
}

function parseStatus(text) {
  if (typeof text !== "string") return null;
  const value = text.toUpperCase();
  if (value === "OPEN" || value === "CLOSED" || value === "ANY") return value;
  return null;
}

function parseOptions(tokens, allowed) {
  const options = {};
  const keys = new Set(allowed);
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 1) return null;
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!keys.has(key) || Object.prototype.hasOwnProperty.call(options, key) || value === "") return null;
    options[key] = value;
  }
  return options;
}

module.exports = { tokenize, parseInteger, parseIdent, parseStatus, parseOptions };
