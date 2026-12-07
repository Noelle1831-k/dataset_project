"use strict";
function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  return parts.filter((part) => part.length > 0);
}
function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^-?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}
function validToken(text, limit = 24) {
  if (typeof text !== "string" || text.length === 0 || text.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}
function decodeArg(text, kind, low = 0, high = 0) {
  if (kind === "int") {
    return parseInteger(text, low, high);
  }
  if (kind === "token") {
    return validToken(text) ? text : null;
  }
  return null;
}
module.exports = { tokenize, parseInteger, validToken, decodeArg };
