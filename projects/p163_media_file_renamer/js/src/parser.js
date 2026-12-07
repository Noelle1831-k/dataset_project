"use strict";

const KINDS = ["IMG", "VID", "AUD"];
const FIELDS = ["name", "kind", "dur", "size", "date"];
const ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-";
const ID_MAX = 16;
const NAME_MAX = 60;
const SIZE_MAX = 10485760;
const DUR_MAX = 86400000;
const DATE_MIN = 19700101;
const DATE_MAX = 21001231;
const HIST_MAX = 32;

class CmdError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  const text = token === undefined ? "" : token.trim();
  if (text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  for (let i = start; i < text.length; i++) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(text);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function readInt(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    throw new CmdError("ARG");
  }
  if (value < low || value > high) {
    throw new CmdError("RANGE");
  }
  return value;
}

function validWord(text, limit) {
  if (!text || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i++) {
    if (ID_CHARS.indexOf(text[i]) < 0) {
      return false;
    }
  }
  return true;
}

function validId(text) {
  return validWord(text, ID_MAX);
}

function validName(text) {
  return validWord(text, NAME_MAX);
}

function validKind(text) {
  return KINDS.indexOf(text) >= 0;
}

function validField(text) {
  return FIELDS.indexOf(text) >= 0;
}

function decodeOptional(text) {
  return text === "-" ? "" : text;
}

function arity(args, want) {
  if (args.length !== want) {
    throw new CmdError("ARG");
  }
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = {
  KINDS, FIELDS, ID_CHARS, ID_MAX, NAME_MAX, SIZE_MAX, DUR_MAX,
  DATE_MIN, DATE_MAX, HIST_MAX, CmdError, tokenize, parseInteger,
  inRange, readInt, validWord, validId, validName, validKind,
  validField, decodeOptional, arity, compareText,
};
