"use strict";

function splitTokens(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function validId(text) {
  if (typeof text !== "string") {
    return false;
  }
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  for (const ch of text) {
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (lower || upper || digit || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseInteger(text) {
  if (typeof text !== "string" || text === "") {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function isQuit(tokens) {
  return tokens.length === 1 && tokens[0] === "QUIT";
}

module.exports = { splitTokens, validId, parseInteger, inRange, isQuit };
