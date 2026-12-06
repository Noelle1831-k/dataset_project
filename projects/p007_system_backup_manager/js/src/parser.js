"use strict";

const MAX_SIZE = 1000000000;
const MAX_ITEMS = 2000000000;

function parseUint(text) {
  if (text === undefined || text === null) {
    return null;
  }
  let s = String(text);
  if (s.length === 0) {
    return null;
  }
  if (s[0] === "+") {
    s = s.slice(1);
  }
  if (s.length === 0) {
    return null;
  }
  for (const ch of s) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return parseInt(s, 10);
}

function tokenize(line) {
  const tokens = [];
  let idx = 0;
  const text = line.replace(/\r/g, "");
  while (idx < text.length) {
    while (idx < text.length && (text[idx] === " " || text[idx] === "\t")) {
      idx += 1;
    }
    if (idx >= text.length) {
      break;
    }
    let start = idx;
    while (idx < text.length && text[idx] !== " " && text[idx] !== "\t") {
      idx += 1;
    }
    tokens.push(text.slice(start, idx));
  }
  return tokens;
}

function isBlank(line) {
  for (const ch of line) {
    if (ch !== " " && ch !== "\t" && ch !== "\r") {
      return false;
    }
  }
  return true;
}

function parseVolumeId(token) {
  if (typeof token !== "string" || token.length < 2) {
    return null;
  }
  const head = token[0];
  if (head !== "V" && head !== "v") {
    return null;
  }
  return parseUint(token.slice(1));
}

module.exports = { MAX_SIZE, MAX_ITEMS, parseUint, tokenize, isBlank, parseVolumeId };
