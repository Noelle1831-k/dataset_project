"use strict";

const ERR_SYNTAX = "SYNTAX";
const ERR_ARG = "ARG";
const ERR_RANGE = "RANGE";
const ERR_DUP = "DUP";
const ERR_MISSING = "MISSING";
const ERR_EMPTY = "EMPTY";

const INSTRUMENTS = ["piano", "drums", "guitar", "bass", "flute", "strings"];
const FIELDS = ["instrument", "tempo", "start", "duration", "volume", "muted"];
const SORT_KEYS = ["id", "tempo", "duration", "score"];

const DEFAULT_VOLUME = 70;
const DEFAULT_MUTED = 0;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isLetter(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 97 && code <= 122) || (code >= 65 && code <= 90);
}

function isDigit(ch) {
  const code = ch.charCodeAt(0);
  return code >= 48 && code <= 57;
}

function isAlnum(ch) {
  return isLetter(ch) || isDigit(ch);
}

function isIntToken(tok) {
  if (tok.length === 0 || tok.length > 9) {
    return false;
  }
  let pos = 0;
  if (tok[0] === "-") {
    pos = 1;
  }
  if (pos >= tok.length) {
    return false;
  }
  for (let i = pos; i < tok.length; i += 1) {
    if (!isDigit(tok[i])) {
      return false;
    }
  }
  return true;
}

function parseInteger(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  return parseInt(tok, 10);
}

function parseBounded(tok, low, high) {
  const val = parseInteger(tok);
  if (val === null || val < low || val > high) {
    return null;
  }
  return val;
}

function isInstrument(tok) {
  return INSTRUMENTS.indexOf(tok.toLowerCase()) >= 0;
}

function isField(tok) {
  return FIELDS.indexOf(tok) >= 0;
}

function validId(tok) {
  if (tok.length < 1 || tok.length > 16) {
    return false;
  }
  if (!isLetter(tok[0])) {
    return false;
  }
  for (let i = 1; i < tok.length; i += 1) {
    const ch = tok[i];
    if (isAlnum(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

module.exports = {
  ERR_SYNTAX,
  ERR_ARG,
  ERR_RANGE,
  ERR_DUP,
  ERR_MISSING,
  ERR_EMPTY,
  INSTRUMENTS,
  FIELDS,
  SORT_KEYS,
  DEFAULT_VOLUME,
  DEFAULT_MUTED,
  tokenize,
  isLetter,
  isDigit,
  isIntToken,
  parseInteger,
  parseBounded,
  isInstrument,
  isField,
  validId,
};
