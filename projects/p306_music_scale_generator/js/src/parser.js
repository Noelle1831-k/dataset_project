"use strict";

const NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
const ID_MIN_LEN = 1;
const ID_MAX_LEN = 12;
const INT_MAX_DIGITS = 9;
const PATTERN_MAX_DEGREES = 12;
const OFFSET_MIN = 0;
const OFFSET_MAX = 11;
const ROOT_MIN = 0;
const ROOT_MAX = 11;
const MAX_HISTORY = 64;
const MAX_K = 64;
const MIN_OCTAVES = 1;
const MAX_OCTAVES = 6;
const WHITESPACE = " \t\r\n\v\f";

function splitTokens(line) {
  const tokens = [];
  let current = "";
  for (const ch of line) {
    if (WHITESPACE.includes(ch)) {
      if (current !== "") {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    tokens.push(current);
  }
  return tokens;
}

function parseInteger(token) {
  if (token.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (token[0] === "-") {
    sign = -1;
    index = 1;
  } else if (token[0] === "+") {
    index = 1;
  }
  if (index >= token.length) {
    return null;
  }
  if (token.length - index > INT_MAX_DIGITS) {
    return null;
  }
  let value = 0;
  while (index < token.length) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    index += 1;
  }
  return sign * value;
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  const length = token.length;
  if (length < ID_MIN_LEN || length > ID_MAX_LEN) {
    return false;
  }
  const first = token[0];
  if (first < "a" || first > "z") {
    return false;
  }
  for (let index = 1; index < length; index += 1) {
    const ch = token[index];
    if (ch >= "a" && ch <= "z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function parseOffset(token) {
  const value = parseInteger(token);
  if (value === null) {
    return null;
  }
  if (value < OFFSET_MIN || value > OFFSET_MAX) {
    return null;
  }
  return value;
}

function parsePattern(token) {
  if (token === undefined || token.length === 0) {
    return null;
  }
  const parts = token.split(",");
  if (parts.length < 1 || parts.length > PATTERN_MAX_DEGREES) {
    return null;
  }
  const offsets = [];
  for (const part of parts) {
    const value = parseOffset(part);
    if (value === null) {
      return null;
    }
    offsets.push(value);
  }
  if (offsets[0] !== OFFSET_MIN) {
    return null;
  }
  let previous = -1;
  for (const value of offsets) {
    if (value <= previous) {
      return null;
    }
    previous = value;
  }
  return offsets;
}

function noteName(midi) {
  const pitch = midi % 12;
  const octave = Math.floor(midi / 12) - 1;
  return NOTE_NAMES[pitch] + String(octave);
}

module.exports = {
  NOTE_NAMES,
  ID_MIN_LEN,
  ID_MAX_LEN,
  INT_MAX_DIGITS,
  PATTERN_MAX_DEGREES,
  OFFSET_MIN,
  OFFSET_MAX,
  ROOT_MIN,
  ROOT_MAX,
  MAX_HISTORY,
  MAX_K,
  MIN_OCTAVES,
  MAX_OCTAVES,
  splitTokens,
  parseInteger,
  validId,
  parsePattern,
  noteName,
};
