"use strict";

const MAX_ID_LEN = 24;
const MAX_LINES = 100000;
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

function splitLine(line) {
  return line.split(/\s+/).filter((tok) => tok.length > 0);
}

function parseInteger(tok) {
  if (!tok) {
    return null;
  }
  let start = 0;
  if (tok[0] === "-" || tok[0] === "+") {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  let value = 0;
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return tok[0] === "-" ? -value : value;
}

function validId(tok) {
  if (!tok || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (ID_CHARS.indexOf(tok[i]) < 0) {
      return false;
    }
  }
  return true;
}

function inLineBounds(value, total) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= 1 && value <= total;
}

function parseTestArgs(args) {
  if (args.length !== 4) {
    return null;
  }
  if (!validId(args[0]) || !validId(args[1])) {
    return null;
  }
  const lo = parseInteger(args[2]);
  const hi = parseInteger(args[3]);
  if (lo === null || hi === null) {
    return null;
  }
  return { tid: args[0], fid: args[1], lo: lo, hi: hi };
}

module.exports = {
  MAX_ID_LEN,
  MAX_LINES,
  splitLine,
  parseInteger,
  validId,
  inLineBounds,
  parseTestArgs,
};
