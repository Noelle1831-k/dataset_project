"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,12}$/;
const LANG_RE = /^[A-Za-z0-9_-]{1,10}$/;
const TAG_RE = /^[A-Za-z0-9_-]{1,12}$/;
const DIGITS_RE = /^\d+$/;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseUint(token, upper) {
  if (!token || !DIGITS_RE.test(token)) {
    return null;
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value > upper) {
    return null;
  }
  return value;
}

function validId(value) {
  return ID_RE.test(value);
}

function validLang(value) {
  return LANG_RE.test(value);
}

function validTag(value) {
  return TAG_RE.test(value);
}

function parseTags(token) {
  if (token === "-") {
    return [];
  }
  const parts = token.split(",");
  if (parts.length > 8) {
    return null;
  }
  const seen = new Set();
  for (const part of parts) {
    if (!validTag(part) || seen.has(part)) {
      return null;
    }
    seen.add(part);
  }
  return parts.slice().sort();
}

function parseSize(token) {
  const value = parseUint(token, 100000);
  if (value === null || value < 1) {
    return null;
  }
  return value;
}

function parseScore(token) {
  return parseUint(token, 100);
}

function parseBound(token) {
  return parseUint(token, 100000);
}

function parseK(token) {
  const value = parseUint(token, 100);
  if (value === null || value < 1) {
    return null;
  }
  return value;
}

function tagCsv(tags) {
  return tags.length > 0 ? tags.join(",") : "-";
}

module.exports = {
  tokenize,
  parseUint,
  validId,
  validLang,
  validTag,
  parseTags,
  parseSize,
  parseScore,
  parseBound,
  parseK,
  tagCsv,
};
