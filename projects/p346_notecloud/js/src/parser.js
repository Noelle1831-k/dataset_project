"use strict";

const MAX_ID_LEN = 23;
const MAX_TITLE_LEN = 31;
const MAX_TAGS = 4;

function isIdent(tok, limit) {
  const max = limit === undefined ? MAX_ID_LEN : limit;
  if (!tok || tok.length > max) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const code = tok.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!digit && !upper && !lower && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function parseInteger(tok, lo, hi) {
  if (!tok) {
    return null;
  }
  let start = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseTags(tok) {
  if (tok === "-") {
    return [];
  }
  const parts = tok.split(",");
  if (parts.length > MAX_TAGS) {
    return null;
  }
  const tags = [];
  for (const part of parts) {
    if (!isIdent(part) || tags.indexOf(part) !== -1) {
      return null;
    }
    tags.push(part);
  }
  return tags;
}

function tagText(tags) {
  if (tags.length === 0) {
    return "-";
  }
  return tags.join(",");
}

module.exports = {
  MAX_ID_LEN,
  MAX_TITLE_LEN,
  MAX_TAGS,
  isIdent,
  parseInteger,
  parseTags,
  tagText,
};
