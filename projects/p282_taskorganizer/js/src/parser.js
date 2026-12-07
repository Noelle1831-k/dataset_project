"use strict";

const MAX_ID_LEN = 16;
const MAX_TAG_LEN = 24;

function splitLine(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function isAsciiAlnum(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return ch >= "0" && ch <= "9";
}

function isValidId(tok) {
  if (!tok || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (!isAsciiAlnum(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function parseInteger(tok) {
  if (!tok) {
    return { ok: false, value: 0 };
  }
  let index = 0;
  let sign = 1;
  if (tok[0] === "+" || tok[0] === "-") {
    if (tok[0] === "-") {
      sign = -1;
    }
    index = 1;
    if (index >= tok.length) {
      return { ok: false, value: 0 };
    }
  }
  let value = 0;
  while (index < tok.length) {
    const ch = tok[index];
    if (ch < "0" || ch > "9") {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 1000000000) {
      return { ok: false, value: 0 };
    }
    index += 1;
  }
  return { ok: true, value: sign * value };
}

function parseIntIn(tok, low, high) {
  const parsed = parseInteger(tok);
  if (!parsed.ok || parsed.value < low || parsed.value > high) {
    return { ok: false, value: 0 };
  }
  return parsed;
}

function isValidTag(tok) {
  if (!tok) {
    return false;
  }
  return tok.length >= 1 && tok.length <= MAX_TAG_LEN;
}

module.exports = {
  MAX_ID_LEN,
  MAX_TAG_LEN,
  splitLine,
  isAsciiAlnum,
  isValidId,
  parseInteger,
  parseIntIn,
  isValidTag,
};
