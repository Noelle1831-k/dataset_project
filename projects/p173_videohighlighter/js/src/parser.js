"use strict";

const MAX_MS = 3600000;
const MAX_SCORE = 1000;
const MAX_CLIPS_LIMIT = 100;
const MAX_ID_LEN = 16;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function isDigitRun(tok) {
  if (!tok || tok.length === 0) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (body.startsWith("-")) {
    sign = -1;
    body = body.slice(1);
  }
  if (!isDigitRun(body)) {
    return null;
  }
  if (body.length > 12) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    value = value * 10 + (body.charCodeAt(i) - 48);
  }
  return sign * value;
}

function validId(tok) {
  if (!tok || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch >= "a" && ch <= "z") {
      continue;
    }
    if (ch >= "A" && ch <= "Z") {
      continue;
    }
    if (ch >= "0" && ch <= "9") {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function classifyInt(tok, lo, hi) {
  const value = parseInteger(tok);
  if (value === null) {
    return { code: "TYPE", value: 0 };
  }
  if (value < lo || value > hi) {
    return { code: "RANGE", value: value };
  }
  return { code: "OK", value: value };
}

module.exports = {
  MAX_MS: MAX_MS,
  MAX_SCORE: MAX_SCORE,
  MAX_CLIPS_LIMIT: MAX_CLIPS_LIMIT,
  MAX_ID_LEN: MAX_ID_LEN,
  tokenize: tokenize,
  isDigitRun: isDigitRun,
  parseInteger: parseInteger,
  validId: validId,
  classifyInt: classifyInt
};
