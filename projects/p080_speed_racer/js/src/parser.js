"use strict";

// Tokenizing plus strictly validated integer parsing for the line protocol.

const MODES = ["S", "T", "M"];
const TRACKS = ["PLAIN", "ALPINE", "COASTAL", "URBAN"];
const WEATHERS = ["CLEAR", "WET", "STORM"];
const MAX_ID_LEN = 31;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(body) * sign;
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function indexOf(table, text) {
  const upper = text.toUpperCase();
  for (let i = 0; i < table.length; i += 1) {
    if (table[i] === upper) {
      return i;
    }
  }
  return -1;
}

function modeIndex(text) {
  return indexOf(MODES, text);
}

function trackIndex(text) {
  return indexOf(TRACKS, text);
}

function weatherIndex(text) {
  return indexOf(WEATHERS, text);
}

function validId(text) {
  if (text.length === 0 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch === " " || ch === "\t") {
      return false;
    }
  }
  return true;
}

module.exports = {
  MODES,
  TRACKS,
  WEATHERS,
  MAX_ID_LEN,
  tokenize,
  parseInteger,
  parseBounded,
  indexOf,
  modeIndex,
  trackIndex,
  weatherIndex,
  validId,
};
