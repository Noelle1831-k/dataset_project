"use strict";

const MODES = ["BUS", "TRAIN", "CAR", "WALK"];

function isSpace(ch) {
  return ch === " " || ch === "\t" || ch === "\r" || ch === "\n" || ch === "\f" || ch === "\v";
}

function splitLine(line) {
  const tokens = [];
  let current = "";
  for (const ch of line) {
    if (isSpace(ch)) {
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

function isAsciiAlnum(ch) {
  const code = ch.charCodeAt(0);
  if (code >= 48 && code <= 57) {
    return true;
  }
  if (code >= 65 && code <= 90) {
    return true;
  }
  if (code >= 97 && code <= 122) {
    return true;
  }
  return false;
}

function isCode(token) {
  if (!token || token.length > 12) {
    return false;
  }
  for (const ch of token) {
    if (!isAsciiAlnum(ch)) {
      return false;
    }
  }
  return true;
}

function isIdent(token) {
  if (!token || token.length > 16) {
    return false;
  }
  for (const ch of token) {
    if (!isAsciiAlnum(ch) && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseIntent(token) {
  if (!token || token.length > 12) {
    return { value: 0, ok: false };
  }
  let sign = 1;
  let start = 0;
  if (token[0] === "-") {
    sign = -1;
    start = 1;
  } else if (token[0] === "+") {
    start = 1;
  }
  if (start >= token.length) {
    return { value: 0, ok: false };
  }
  let total = 0;
  for (let pos = start; pos < token.length; pos += 1) {
    const code = token.charCodeAt(pos);
    if (code < 48 || code > 57) {
      return { value: 0, ok: false };
    }
    total = total * 10 + (code - 48);
    if (total > 1000000000) {
      return { value: 0, ok: false };
    }
  }
  return { value: sign * total, ok: true };
}

function parseBounded(token, low, high) {
  const parsed = parseIntent(token);
  if (!parsed.ok) {
    return { value: 0, status: 1 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { value: 0, status: 2 };
  }
  return { value: parsed.value, status: 0 };
}

function parseMode(token) {
  const upper = token.toUpperCase();
  for (const mode of MODES) {
    if (mode === upper) {
      return mode;
    }
  }
  return null;
}

module.exports = {
  MODES,
  splitLine,
  isAsciiAlnum,
  isCode,
  isIdent,
  parseIntent,
  parseBounded,
  parseMode
};
