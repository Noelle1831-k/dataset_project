"use strict";

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  const start = text[0] === "+" || text[0] === "-" ? 1 : 0;
  if (start >= text.length) {
    return null;
  }
  for (let index = start; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseUint(text) {
  const value = parseIntStrict(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parsePositive(text) {
  const value = parseIntStrict(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parseName(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  if (text.length > 24) {
    return null;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") ||
      (ch >= "0" && ch <= "9") || ch === "_" || ch === "-" || ch === ".";
    if (!ok) {
      return null;
    }
  }
  return text;
}

function inRange(text, low, high) {
  const value = parseIntStrict(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parsePayload(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  const segments = text.split(",");
  if (segments.length < 1 || segments.length > 8) {
    return null;
  }
  const parsed = [];
  for (let index = 0; index < segments.length; index += 1) {
    const parts = segments[index].split(":");
    if (parts.length !== 2) {
      return null;
    }
    const cat = inRange(parts[0], 1, 5);
    const hits = parseUint(parts[1]);
    if (cat === null || hits === null) {
      return null;
    }
    parsed.push([cat, hits]);
  }
  return parsed;
}

module.exports = {
  splitTokens,
  parseIntStrict,
  parseUint,
  parsePositive,
  parseName,
  inRange,
  parsePayload,
};
