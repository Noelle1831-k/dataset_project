"use strict";

function tokenizeLine(raw) {
  const text = raw.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = {};
  let error = null;
  for (const token of parts.slice(1)) {
    const first = token.indexOf("=");
    const last = token.lastIndexOf("=");
    if (first < 1 || first !== last || first === token.length - 1) {
      error = "ERR BAD_ARGS";
      continue;
    }
    const key = token.slice(0, first);
    const value = token.slice(first + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      error = "ERR BAD_ARGS";
      continue;
    }
    args[key] = value;
  }
  return { command, args, error };
}

function parseInteger(text) {
  if (typeof text !== "string" || !text) return null;
  const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
  if (!body) return null;
  for (const char of body) {
    if (char < "0" || char > "9") return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function isValidId(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > 16) return false;
  for (const char of value) {
    const code = char.charCodeAt(0);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && char !== "_") return false;
  }
  return true;
}

function hasExactKeys(line, keys) {
  if (line.error) return false;
  const actual = Object.keys(line.args);
  if (actual.length !== keys.length) return false;
  return keys.every((key) => Object.prototype.hasOwnProperty.call(line.args, key));
}

module.exports = { tokenizeLine, parseInteger, isValidId, hasExactKeys };
