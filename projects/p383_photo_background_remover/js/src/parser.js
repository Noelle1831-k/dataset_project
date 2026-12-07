"use strict";

class Err extends Error {
  constructor(code, detail) {
    super(code);
    this.code = code;
    this.detail = detail || "";
  }

  render() {
    if (this.detail) {
      return "ERR " + this.code + " " + this.detail;
    }
    return "ERR " + this.code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parse_int(tok) {
  if (tok === undefined || tok === null) {
    throw new Err("ARGS");
  }
  let i = 0;
  if (i < tok.length && tok[i] === "-") {
    i += 1;
  }
  if (i >= tok.length) {
    throw new Err("ARGS");
  }
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      throw new Err("ARGS");
    }
    i += 1;
  }
  return parseInt(tok, 10);
}

function in_range(value, low, high) {
  if (value < low || value > high) {
    throw new Err("RANGE");
  }
  return value;
}

function valid_id(text) {
  if (!text || text.length > 12) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const isLower = ch >= "a" && ch <= "z";
    const isDigit = ch >= "0" && ch <= "9";
    if (!isLower && !isDigit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function need_id(text) {
  if (!valid_id(text)) {
    throw new Err("SYNTAX");
  }
  return text;
}

function need_argc(args, count) {
  if (args.length !== count) {
    throw new Err("ARGS");
  }
  return args;
}

module.exports = { Err, tokenize, parse_int, in_range, valid_id, need_id, need_argc };
