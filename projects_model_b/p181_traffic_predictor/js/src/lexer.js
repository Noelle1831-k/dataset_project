"use strict";

const MAX_TOKEN = 24;

function lexLine(line) {
  const text = line.trim();
  if (!text) {
    return null;
  }
  const parts = text.split(/\s+/);
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

function isToken(text, limit = MAX_TOKEN) {
  if (!text || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const alpha = (code >= 48 && code <= 57) || (code >= 65 && code <= 90)
      || (code >= 97 && code <= 122);
    if (!alpha && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text) {
  if (!text || text.length > 12 || !/^[0-9]+$/.test(text)) {
    return null;
  }
  return Number(text);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function parseBounded(text, low, high) {
  const value = parseIntStrict(text);
  if (value === null) {
    return { value: null, error: "BAD_INT" };
  }
  if (!inRange(value, low, high)) {
    return { value, error: "BAD_RANGE" };
  }
  return { value, error: null };
}

function parseField(text) {
  const field = text.toLowerCase();
  if (field === "volume" || field === "capacity"
      || field === "freeflow" || field === "status") {
    return field;
  }
  return null;
}

function parseStatus(text) {
  const status = text.toUpperCase();
  return status === "OPEN" || status === "CLOSED" ? status : null;
}

module.exports = {
  MAX_TOKEN, lexLine, isToken, parseIntStrict, inRange,
  parseBounded, parseField, parseStatus
};
