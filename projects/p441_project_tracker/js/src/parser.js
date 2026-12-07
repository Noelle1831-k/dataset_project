"use strict";

const STATUSES = ["TODO", "DOING", "DONE"];
const INT_MAX = 1000000000;

function validName(tok, maxlen) {
  if (typeof tok !== "string" || tok.length < 1 || tok.length > maxlen) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!(upper || lower || digit || ch === "_")) {
      return false;
    }
  }
  return true;
}

function validId(tok) {
  return validName(tok, 8);
}

function validProject(tok) {
  return validName(tok, 10);
}

function validAssignee(tok) {
  return validName(tok, 12);
}

function validStatus(tok) {
  return STATUSES.indexOf(tok) >= 0;
}

function parseIntStrict(tok) {
  if (typeof tok !== "string" || tok.length === 0) {
    return null;
  }
  let i = 0;
  let neg = false;
  if (tok[0] === "-") {
    neg = true;
    i = 1;
  } else if (tok[0] === "+") {
    i = 1;
  }
  if (i >= tok.length) {
    return null;
  }
  let acc = 0;
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    const digit = ch.charCodeAt(0) - 48;
    if (acc > Math.floor((INT_MAX - digit) / 10)) {
      return null;
    }
    acc = acc * 10 + digit;
    i += 1;
  }
  return neg ? -acc : acc;
}

function parseRange(tok, lo, hi) {
  const value = parseIntStrict(tok);
  if (value === null) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function statusIndex(tok) {
  for (let i = 0; i < STATUSES.length; i += 1) {
    if (STATUSES[i] === tok) {
      return i;
    }
  }
  return -1;
}

module.exports = {
  STATUSES,
  INT_MAX,
  validName,
  validId,
  validProject,
  validAssignee,
  validStatus,
  parseIntStrict,
  parseRange,
  splitLine,
  statusIndex,
};
