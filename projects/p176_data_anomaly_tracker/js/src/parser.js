"use strict";

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  const start = (text[0] === "+" || text[0] === "-") ? 1 : 0;
  if (start === text.length) {
    return null;
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -1000000000 || value > 1000000000) {
    return null;
  }
  return value;
}

function validId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 20) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95)) {
      return false;
    }
  }
  return true;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return null;
  }
  return parts;
}

function parseBounds(parts, index) {
  if (parts.length !== index + 2) {
    return null;
  }
  const low = parseInteger(parts[index]);
  const high = parseInteger(parts[index + 1]);
  if (low === null || high === null) {
    return null;
  }
  if (low < 0 || high > 1000000000 || low > high) {
    return null;
  }
  return [low, high];
}

module.exports = { parseInteger, validId, tokenize, parseBounds };
