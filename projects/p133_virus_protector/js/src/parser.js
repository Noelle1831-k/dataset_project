"use strict";

const STATUS_DETECTED = "DETECTED";
const STATUS_QUARANTINED = "QUARANTINED";
const STATUS_REMOVED = "REMOVED";
const VALID_STATUSES = [STATUS_DETECTED, STATUS_QUARANTINED, STATUS_REMOVED];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlphaNum(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || isDigit(ch);
}

function isValidId(text) {
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!(isAlphaNum(ch) || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function isValidName(text) {
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!(isAlphaNum(ch) || ch === "_" || ch === "-" || ch === "." || ch === "/")) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text) {
  if (text.length === 0) {
    return { ok: false, value: 0 };
  }
  let start = 0;
  if (text[0] === "-" || text[0] === "+") {
    start = 1;
  }
  if (start === text.length) {
    return { ok: false, value: 0 };
  }
  for (let i = start; i < text.length; i += 1) {
    if (!isDigit(text[i])) {
      return { ok: false, value: 0 };
    }
  }
  return { ok: true, value: Number(text) };
}

function parseSeverity(text) {
  const parsed = parseIntStrict(text);
  if (!parsed.ok || parsed.value < 1 || parsed.value > 5) {
    return null;
  }
  return parsed.value;
}

function parseSize(text) {
  const parsed = parseIntStrict(text);
  if (!parsed.ok || parsed.value < 0 || parsed.value > 1000000000) {
    return null;
  }
  return parsed.value;
}

function parseStatus(text) {
  const upper = text.toUpperCase();
  if (upper === "ALL") {
    return "ALL";
  }
  if (VALID_STATUSES.indexOf(upper) >= 0) {
    return upper;
  }
  return null;
}

function parseLimit(text) {
  const parsed = parseIntStrict(text);
  if (!parsed.ok || parsed.value < 0 || parsed.value > 100) {
    return null;
  }
  return parsed.value;
}

module.exports = {
  STATUS_DETECTED,
  STATUS_QUARANTINED,
  STATUS_REMOVED,
  tokenize,
  isValidId,
  isValidName,
  parseIntStrict,
  parseSeverity,
  parseSize,
  parseStatus,
  parseLimit,
};
