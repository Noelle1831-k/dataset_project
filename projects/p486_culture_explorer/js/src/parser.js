"use strict";

const MEDIUMS = ["LIT", "MUS", "ART", "FILM"];
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return { ok: false, value: 0 };
  }
  let i = 0;
  let sign = 1;
  let total = 0;
  if (tok[0] === "-") {
    sign = -1;
    i = 1;
  } else if (tok[0] === "+") {
    i = 1;
  }
  if (i >= tok.length) {
    return { ok: false, value: 0 };
  }
  while (i < tok.length) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { ok: false, value: 0 };
    }
    total = total * 10 + (code - 48);
    if (total > INT_LIMIT) {
      return { ok: false, value: 0 };
    }
    i += 1;
  }
  return { ok: true, value: sign * total };
}

function isWord(tok, maxlen) {
  if (tok === undefined || tok === null || tok.length === 0 || tok.length > maxlen) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (digit || upper || lower) {
      continue;
    }
    if (code === 45 || code === 95) {
      continue;
    }
    return false;
  }
  return true;
}

function isMedium(tok) {
  return MEDIUMS.indexOf(tok) >= 0;
}

function isStar(tok) {
  return tok === "*";
}

function validYear(v) {
  return v >= 1000 && v <= 2100;
}

function validScore(v) {
  return v >= 0 && v <= 100;
}

module.exports = {
  MEDIUMS,
  tokenize,
  parseInteger,
  isWord,
  isMedium,
  isStar,
  validYear,
  validScore
};
