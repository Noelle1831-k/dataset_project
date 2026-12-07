"use strict";

const NAME_RE = /^[a-z0-9_]{1,16}$/;
const STR_RE = /^[A-Za-z0-9_.:/-]{1,16}$/;
const INT_RE = /^-?[0-9]{1,9}$/;
const FORMATS = ["csv", "tsv", "json", "xml"];
const TYPES = ["int", "str", "bool"];
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (const part of parts) {
    if (part.length > 0) {
      tokens.push(part);
    }
  }
  return tokens;
}

function validName(tok) {
  return NAME_RE.test(tok);
}

function validFormat(tok) {
  return FORMATS.indexOf(tok) >= 0;
}

function validType(tok) {
  return TYPES.indexOf(tok) >= 0;
}

function parseIndex(tok) {
  if (!tok || !/^[0-9]+$/.test(tok) || tok.length > 12) {
    return null;
  }
  const val = parseInt(tok, 10);
  if (!Number.isFinite(val)) {
    return null;
  }
  return val;
}

function parseK(tok) {
  const val = parseIndex(tok);
  if (val === null || val > 1000000) {
    return null;
  }
  return val;
}

function coerceCell(raw, ctype) {
  if (raw === "NULL") {
    return "NULL";
  }
  if (ctype === "int") {
    if (!INT_RE.test(raw)) {
      return null;
    }
    const val = Number(raw);
    if (val < -INT_LIMIT || val > INT_LIMIT) {
      return null;
    }
    return String(val);
  }
  if (ctype === "bool") {
    const low = raw.toLowerCase();
    if (low === "1" || low === "true") {
      return "1";
    }
    if (low === "0" || low === "false") {
      return "0";
    }
    return null;
  }
  if (ctype === "str") {
    if (raw === "NULL" || !STR_RE.test(raw)) {
      return null;
    }
    return raw;
  }
  return null;
}

module.exports = {
  tokenize,
  validName,
  validFormat,
  validType,
  parseIndex,
  parseK,
  coerceCell,
};
