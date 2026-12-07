"use strict";

const MAX_ID = 12;
const MAX_BODY = 64;
const MIN_PRIO = 1;
const MAX_PRIO = 5;
const MAX_RANK = 100;
const MAX_TOKENS = 8;

function splitTokens(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  if (parts.length > MAX_TOKENS) {
    return null;
  }
  return parts;
}

function isPrintable(ch) {
  const code = ch.charCodeAt(0);
  return code >= 32 && code <= 126;
}

function validId(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > MAX_ID) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const isLower = ch >= "a" && ch <= "z";
    const isUpper = ch >= "A" && ch <= "Z";
    const isDigit = ch >= "0" && ch <= "9";
    if (isLower || isUpper || isDigit || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function validText(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > MAX_BODY) {
    return false;
  }
  for (const ch of tok) {
    if (!isPrintable(ch) || ch === " ") {
      return false;
    }
  }
  return true;
}

function parseBounded(tok, lo, hi) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let start = 0;
  let negative = false;
  if (tok[0] === "-") {
    negative = true;
    start = 1;
  } else if (tok[0] === "+") {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (!(ch >= "0" && ch <= "9")) {
      return null;
    }
  }
  if (tok.length - start > 9) {
    return null;
  }
  let value = parseInt(tok.slice(start), 10);
  if (negative) {
    value = -value;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parsePrio(tok) {
  return parseBounded(tok, MIN_PRIO, MAX_PRIO);
}

function parseRank(tok) {
  return parseBounded(tok, 1, MAX_RANK);
}

function lowerAscii(text) {
  let out = "";
  for (const ch of text) {
    if (ch >= "A" && ch <= "Z") {
      out += String.fromCharCode(ch.charCodeAt(0) + 32);
    } else {
      out += ch;
    }
  }
  return out;
}

function contains(haystack, needle) {
  const h = lowerAscii(haystack);
  const n = lowerAscii(needle);
  if (n.length === 0) {
    return true;
  }
  if (n.length > h.length) {
    return false;
  }
  const limit = h.length - n.length + 1;
  let i = 0;
  while (i < limit) {
    if (h.slice(i, i + n.length) === n) {
      return true;
    }
    i += 1;
  }
  return false;
}

module.exports = {
  MAX_ID,
  MAX_BODY,
  MAX_TOKENS,
  splitTokens,
  validId,
  validText,
  parsePrio,
  parseRank,
  lowerAscii,
  contains,
};
