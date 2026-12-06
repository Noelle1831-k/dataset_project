"use strict";

// Line tokenizer and primitive validators for the data explorer CLI.

const MAX_COLS = 8;
const MAX_NAME = 15;
const INT_LIMIT = 1000000000;

const ERR = {
  SYNTAX: "SYNTAX",
  BAD_NAME: "BAD_NAME",
  DUP_COL: "DUP_COL",
  ARITY: "ARITY",
  TOO_MANY: "TOO_MANY_COLS",
  BAD_INT: "BAD_INT",
  BAD_OP: "BAD_OP",
  BAD_ARG: "BAD_ARG",
  BAD_AGG: "BAD_AGG",
  TABLE_LIMIT: "TABLE_LIMIT",
  NO_TABLE: "NO_TABLE",
  TABLE_EXISTS: "TABLE_EXISTS",
  NO_ROW: "NO_ROW",
  ROW_EXISTS: "ROW_EXISTS",
  NO_COL: "NO_COL",
  NO_HISTORY: "NO_HISTORY",
  UNKNOWN_CMD: "UNKNOWN_CMD"
};

function fail(code) {
  console.log("ERR " + code);
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/).filter((tok) => tok.length > 0);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  const lower = ch >= "a" && ch <= "z";
  const upper = ch >= "A" && ch <= "Z";
  return lower || upper;
}

function validName(tok) {
  if (typeof tok !== "string" || tok.length === 0 || tok.length > MAX_NAME) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (!isAlpha(ch) && !isDigit(ch) && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseInteger(tok) {
  if (typeof tok !== "string" || tok.length === 0) {
    return null;
  }
  let body = tok;
  if (tok[0] === "+" || tok[0] === "-") {
    body = tok.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (!isDigit(body[i])) {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isSafeInteger(value) || value < -INT_LIMIT || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function parseCols(tok) {
  const raw = tok.split(",");
  if (raw.length > MAX_COLS) {
    return { names: null, error: ERR.TOO_MANY };
  }
  const names = [];
  for (let i = 0; i < raw.length; i += 1) {
    const part = raw[i];
    if (!validName(part)) {
      return { names: null, error: ERR.BAD_NAME };
    }
    for (let j = 0; j < names.length; j += 1) {
      if (names[j] === part) {
        return { names: null, error: ERR.DUP_COL };
      }
    }
    names.push(part);
  }
  return { names: names, error: null };
}

module.exports = { MAX_COLS, MAX_NAME, INT_LIMIT, ERR, fail, splitLine, validName, parseInteger, parseCols };
