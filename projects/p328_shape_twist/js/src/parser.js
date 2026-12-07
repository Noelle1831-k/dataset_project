"use strict";

const MIN_INT = -1000000;
const MAX_INT = 1000000;
const MAX_ID_LEN = 16;

function splitTokens(line) {
  const tokens = [];
  let current = "";
  for (let index = 0; index < line.length; index += 1) {
    const ch = line[index];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function parseIntStrict(token) {
  if (!token || token.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (token[0] === "-") {
    sign = -1;
    index = 1;
  }
  if (index >= token.length) {
    return null;
  }
  let value = 0;
  let digits = 0;
  while (index < token.length) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    digits += 1;
    if (digits > 7) {
      return null;
    }
    index += 1;
  }
  value = value * sign;
  if (value < MIN_INT || value > MAX_INT) {
    return null;
  }
  return value;
}

function parseBounded(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (!token || token.length > MAX_ID_LEN) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (upper || lower || digit) {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function parseKind(token) {
  const text = token.toUpperCase();
  if (text.length !== 1) {
    return null;
  }
  if (text === "S" || text === "T" || text === "C") {
    return text;
  }
  return null;
}

function parseMask(token) {
  const text = token.toUpperCase();
  const names = ["FULL", "RING", "DIAG", "CORNER", "HALF"];
  for (let index = 0; index < names.length; index += 1) {
    if (text === names[index]) {
      return names[index];
    }
  }
  return null;
}

function parseRect(tokens, start, width, height) {
  if (tokens.length < start + 4) {
    return null;
  }
  const x1 = parseBounded(tokens[start], 0, 1000000);
  const y1 = parseBounded(tokens[start + 1], 0, 1000000);
  const x2 = parseBounded(tokens[start + 2], 0, 1000000);
  const y2 = parseBounded(tokens[start + 3], 0, 1000000);
  if (x1 === null || y1 === null || x2 === null || y2 === null) {
    return null;
  }
  if (x1 > x2 || y1 > y2) {
    return null;
  }
  if (x2 >= width || y2 >= height) {
    return null;
  }
  return [x1, y1, x2, y2];
}

module.exports = {
  splitTokens,
  parseIntStrict,
  parseBounded,
  validId,
  parseKind,
  parseMask,
  parseRect,
};
