"use strict";

const MAX_DIM = 20;
const MAX_COLOR = 9;
const MAX_PATH = 400;
const MAX_ANCHORS = 64;

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parse_int(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (tok[0] === "-") {
    sign = -1;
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
  return sign * value;
}

function parse_args(tokens, count) {
  if (tokens.length !== count) {
    return null;
  }
  const out = [];
  for (const tok of tokens) {
    const value = parse_int(tok);
    if (value === null) {
      return null;
    }
    out.push(value);
  }
  return out;
}

function in_range(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function dim_ok(value) {
  return in_range(value, 1, MAX_DIM);
}

function color_ok(value) {
  return in_range(value, 1, MAX_COLOR);
}

function cell_ok(rows, cols, r, c) {
  if (!in_range(r, 1, rows)) {
    return false;
  }
  if (!in_range(c, 1, cols)) {
    return false;
  }
  return true;
}

function parse_path(tokens, need) {
  if (tokens.length !== need) {
    return null;
  }
  const flat = [];
  for (const tok of tokens) {
    const value = parse_int(tok);
    if (value === null) {
      return null;
    }
    flat.push(value);
  }
  const out = [];
  for (let i = 0; i < flat.length; i += 2) {
    out.push([flat[i], flat[i + 1]]);
  }
  return out;
}

module.exports = {
  MAX_DIM,
  MAX_COLOR,
  MAX_PATH,
  MAX_ANCHORS,
  tokenize,
  parse_int,
  parse_args,
  in_range,
  dim_ok,
  color_ok,
  cell_ok,
  parse_path,
};
