"use strict";

const MAX_TOKENS = 16;
const INT_LIMIT = 1000000;
const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;

function tokenize(line) {
  const tokens = [];
  for (const raw of line.split(/\s+/)) {
    if (!raw) {
      continue;
    }
    if (tokens.length >= MAX_TOKENS) {
      break;
    }
    tokens.push(raw);
  }
  return tokens;
}

function isComment(tokens) {
  return tokens.length > 0 && tokens[0].startsWith("#");
}

function splitPairs(tokens) {
  const command = tokens[0].toUpperCase();
  const pairs = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const tok = tokens[i];
    const cut = tok.indexOf("=");
    if (cut <= 0 || cut === tok.length - 1) {
      return { command, pairs: null };
    }
    pairs.push([tok.slice(0, cut).toLowerCase(), tok.slice(cut + 1)]);
  }
  return { command, pairs };
}

function decodeInt(raw) {
  if (typeof raw !== "string" || raw.length === 0) {
    return null;
  }
  let body = raw;
  if (raw[0] === "+" || raw[0] === "-") {
    body = raw.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(raw);
  if (!Number.isInteger(value) || Math.abs(value) > INT_LIMIT) {
    return null;
  }
  return value;
}

function decodeIdent(raw) {
  if (typeof raw !== "string" || !ID_PATTERN.test(raw)) {
    return null;
  }
  return raw;
}

function decodeCell(raw) {
  if (typeof raw !== "string") {
    return null;
  }
  const cut = raw.indexOf(",");
  if (cut <= 0 || cut === raw.length - 1) {
    return null;
  }
  const x = decodeInt(raw.slice(0, cut));
  const y = decodeInt(raw.slice(cut + 1));
  if (x === null || y === null) {
    return null;
  }
  return [x, y];
}

function lookup(pairs, key) {
  let found;
  for (const [name, value] of pairs) {
    if (name === key) {
      found = value;
    }
  }
  return found;
}

function rejectUnknown(pairs, allowed) {
  for (const [name] of pairs) {
    if (!allowed.includes(name)) {
      return true;
    }
  }
  return false;
}

module.exports = {
  tokenize,
  isComment,
  splitPairs,
  decodeInt,
  decodeIdent,
  decodeCell,
  lookup,
  rejectUnknown,
};
