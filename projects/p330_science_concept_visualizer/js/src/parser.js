"use strict";

const DOMAINS = ["ATOM", "ECO", "CHEM", "ASTRO"];
const ID_MAX_LEN = 24;
const TITLE_MAX_LEN = 20;
const TAG_MAX_COUNT = 8;

function tokenize(line) {
  const raw = line.trim();
  if (raw === "" || raw.startsWith("#")) {
    return [];
  }
  const tokens = [];
  for (const part of raw.split(/\s+/)) {
    if (part === "|") {
      continue;
    }
    tokens.push(part);
  }
  return tokens;
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let sign = 1;
  let body = token;
  if (body[0] === "+") {
    body = body.slice(1);
  } else if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  let value = 0;
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 1000000000000000) {
      return null;
    }
  }
  return sign * value;
}

function isWord(token, maxLen) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length < 1 || token.length > maxLen) {
    return false;
  }
  for (const ch of token) {
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (!digit && !lower && !upper && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function isValidId(token) {
  return isWord(token, ID_MAX_LEN);
}

function normalizeDomain(token) {
  if (token === undefined || token === null) {
    return null;
  }
  const upper = token.toUpperCase();
  return DOMAINS.includes(upper) ? upper : null;
}

function splitTags(token) {
  if (token === "-") {
    return [];
  }
  if (token === undefined || token === null || token === "") {
    return null;
  }
  const parts = token.split(",");
  if (parts.length > TAG_MAX_COUNT) {
    return null;
  }
  const seen = new Set();
  const tags = [];
  for (const part of parts) {
    if (!isWord(part, ID_MAX_LEN)) {
      return null;
    }
    if (seen.has(part)) {
      continue;
    }
    seen.add(part);
    tags.push(part);
  }
  return tags;
}

function intInRange(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return [null, "BAD_NUM"];
  }
  if (value < low || value > high) {
    return [null, "BAD_RANGE"];
  }
  return [value, null];
}

module.exports = {
  DOMAINS,
  ID_MAX_LEN,
  TITLE_MAX_LEN,
  TAG_MAX_COUNT,
  tokenize,
  parseInteger,
  isWord,
  isValidId,
  normalizeDomain,
  splitTags,
  intInRange,
};
