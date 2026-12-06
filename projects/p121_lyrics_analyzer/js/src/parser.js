"use strict";

const MAX_ID = 16;
const MAX_TITLE = 40;
const MAX_WORDS = 200;
const MAX_SONGS = 12;
const MAX_HIST = 16;

const LINE_SEP = "/";
const WORD_SEP = "_";

function splitFields(line) {
  const fields = [];
  for (const token of line.split(/\s+/)) {
    if (token.length > 0) {
      fields.push(token);
    }
  }
  return fields;
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return parseInt(text, 10);
}

function parseNonneg(text) {
  const value = parseIntStrict(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function validId(text) {
  if (text === undefined || text === null || text.length === 0 || text.length > MAX_ID) {
    return false;
  }
  const first = text[0].toLowerCase();
  if (first < "a" || first > "z") {
    return false;
  }
  for (const ch of text) {
    const low = ch.toLowerCase();
    if ((low >= "a" && low <= "z") || (ch >= "0" && ch <= "9") || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function normalizeWord(token) {
  const lowered = token.toLowerCase();
  let out = "";
  for (const ch of lowered) {
    if ((ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "'") {
      out += ch;
    }
  }
  return out;
}

function parseLyrics(text) {
  const lines = [];
  for (const rawLine of text.split(LINE_SEP)) {
    const words = [];
    for (const token of rawLine.split(WORD_SEP)) {
      const word = normalizeWord(token);
      if (word.length > 0) {
        words.push(word);
      }
    }
    if (words.length > 0) {
      lines.push(words);
    }
  }
  return lines;
}

module.exports = {
  MAX_ID,
  MAX_TITLE,
  MAX_WORDS,
  MAX_SONGS,
  MAX_HIST,
  splitFields,
  parseIntStrict,
  parseNonneg,
  validId,
  normalizeWord,
  parseLyrics,
};
