"use strict";

const KINDS = ["UNIT", "EDGE", "ERR", "PERF"];
const MIN_ARG = -1000;
const MAX_ARG = 1000;
const MAX_NAME = 16;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parse_int(tok) {
  if (!tok) {
    return null;
  }
  let i = 0;
  let neg = false;
  if (tok[0] === "-") {
    neg = true;
    i = 1;
  }
  if (i >= tok.length) {
    return null;
  }
  let j = i;
  while (j < tok.length && tok[j] >= "0" && tok[j] <= "9") {
    j += 1;
  }
  if (j !== tok.length) {
    return null;
  }
  const val = Number(tok.slice(i, j));
  if (!Number.isSafeInteger(val)) {
    return null;
  }
  return neg ? -val : val;
}

function parse_kind(tok) {
  for (let i = 0; i < KINDS.length; i += 1) {
    if (KINDS[i] === tok) {
      return i;
    }
  }
  return -1;
}

function kind_name(idx) {
  if (idx < 0 || idx >= KINDS.length) {
    return "?";
  }
  return KINDS[idx];
}

function valid_name(tok) {
  if (tok.length < 1 || tok.length > MAX_NAME) {
    return false;
  }
  for (const ch of tok) {
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9") || ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function parse_vector(tokens, arity) {
  if (tokens.length !== arity) {
    return null;
  }
  const out = [];
  for (const tok of tokens) {
    const v = parse_int(tok);
    if (v === null || v < MIN_ARG || v > MAX_ARG) {
      return null;
    }
    out.push(v);
  }
  return out;
}

function parse_range(loTok, hiTok) {
  const lo = parse_int(loTok);
  const hi = parse_int(hiTok);
  if (lo === null || hi === null) {
    return null;
  }
  if (lo < MIN_ARG || lo > MAX_ARG || hi < MIN_ARG || hi > MAX_ARG) {
    return null;
  }
  if (lo > hi) {
    return null;
  }
  return [lo, hi];
}

module.exports = {
  KINDS,
  MIN_ARG,
  MAX_ARG,
  MAX_NAME,
  tokenize,
  parse_int,
  parse_kind,
  kind_name,
  valid_name,
  parse_vector,
  parse_range,
};
