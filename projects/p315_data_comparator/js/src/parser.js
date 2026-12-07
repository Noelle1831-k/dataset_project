"use strict";

const INT_MIN = -1000000;
const INT_MAX = 1000000;
const MAX_COLS = 12;
const MAX_ROWS = 200;
const MAX_SETS = 20;
const MAX_HISTORY = 150;
const MAX_UNDO = 100;
const MAX_ROW_ID = 1000000;

function tokenize(line) {
  return line.split(/\s+/).filter((tok) => tok.length > 0);
}

function isName(tok) {
  if (typeof tok !== "string" || tok.length === 0 || tok.length > 24) {
    return false;
  }
  const first = tok.charAt(0);
  if (!/[A-Za-z_]/.test(first)) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(tok);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || String(tok).length === 0) {
    return null;
  }
  let body = String(tok);
  if (body.charAt(0) === "-" || body.charAt(0) === "+") {
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body.charAt(i);
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(tok);
}

function parseValue(tok) {
  const val = parseInteger(tok);
  if (val === null || val < INT_MIN || val > INT_MAX) {
    return null;
  }
  return val;
}

function parseRowId(tok) {
  const val = parseInteger(tok);
  if (val === null || val < 1 || val > MAX_ROW_ID) {
    return null;
  }
  return val;
}

function parseCount(tok) {
  const val = parseInteger(tok);
  if (val === null || val < 1 || val > MAX_UNDO) {
    return null;
  }
  return val;
}

module.exports = {
  INT_MIN, INT_MAX, MAX_COLS, MAX_ROWS, MAX_SETS, MAX_HISTORY,
  MAX_UNDO, MAX_ROW_ID, tokenize, isName, parseInteger, parseValue,
  parseRowId, parseCount,
};
