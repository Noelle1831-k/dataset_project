"use strict";

const MAX_DIGITS = 9;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function cmdName(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function parse_int(token) {
  if (token === undefined || token === null || token.length === 0) {
    return { ok: false, value: 0 };
  }
  let i = 0;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    if (token[0] === "-") {
      sign = -1;
    }
    i = 1;
  }
  if (i >= token.length) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  let digits = 0;
  while (i < token.length) {
    const code = token.charCodeAt(i);
    if (code < 48 || code > 57) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (code - 48);
    digits += 1;
    if (digits > MAX_DIGITS) {
      return { ok: false, value: 0 };
    }
    i += 1;
  }
  return { ok: true, value: sign * value };
}

function argInt(tokens, idx) {
  if (idx >= tokens.length) {
    return { ok: false, value: 0 };
  }
  return parse_int(tokens[idx]);
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function hasArgs(tokens, count) {
  return tokens.length - 1 === count;
}

function err(code) {
  return "ERR " + code;
}

module.exports = { tokenize, cmdName, argInt, inRange, hasArgs, err };
