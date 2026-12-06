"use strict";

// Line tokenisation and lexical helpers shared by the review rules.
const PY_SPACE = /[ \t\r\n\v\f]/;
const GROUP_RE = /^GRP-(\d+)-(\d+)$/;
const NAME_RE = /^[A-Za-z_][A-Za-z0-9_]*$/;
const LOWER_RE = /[a-z]/;

function isPySpace(ch) {
  return PY_SPACE.test(ch);
}

function isBlank(line) {
  let i = 0;
  while (i < line.length) {
    if (!isPySpace(line[i])) {
      return false;
    }
    i += 1;
  }
  return true;
}

function splitLines(text) {
  return text.split("\n");
}

function isTokenSpace(ch) {
  return ch === " " || ch === "\t" || ch === "\r";
}

function tokenize(text) {
  const lines = splitLines(text);
  const out = [];
  for (let idx = 0; idx < lines.length; idx += 1) {
    const line = lines[idx];
    let pos = 0;
    while (pos < line.length) {
      if (isTokenSpace(line[pos])) {
        pos += 1;
        continue;
      }
      const start = pos;
      while (pos < line.length && !isTokenSpace(line[pos])) {
        pos += 1;
      }
      out.push({ tok: line.slice(start, pos), line: idx + 1, pos: start });
    }
  }
  return out;
}

// GRP-a-b => { lo, hi } only when a <= b, matching Python re.fullmatch.
function parseGroup(tok) {
  const m = GROUP_RE.exec(tok);
  if (m === null) {
    return null;
  }
  const lo = Math.min(parseInt(m[1], 10), 1000000000);
  const hi = Math.min(parseInt(m[2], 10), 1000000000);
  if (!(lo <= hi)) {
    return null;
  }
  return { lo, hi };
}

// Mirrors Python str.isalnum for ASCII-only tokens.
function isAlnumToken(tok) {
  return /^[A-Za-z0-9]+$/.test(tok);
}

function isNameToken(tok) {
  if (tok.length < 3) {
    return false;
  }
  if (!NAME_RE.test(tok)) {
    return false;
  }
  return !LOWER_RE.test(tok);
}

// Python str.split() with no argument: every whitespace run separates words.
function words(raw) {
  const parts = [];
  let i = 0;
  while (i < raw.length) {
    while (i < raw.length && isPySpace(raw[i])) {
      i += 1;
    }
    if (i >= raw.length) {
      break;
    }
    const start = i;
    while (i < raw.length && !isPySpace(raw[i])) {
      i += 1;
    }
    parts.push(raw.slice(start, i));
  }
  return parts;
}

function splitHead(rest) {
  if (rest.length === 0) {
    return null;
  }
  const parts = words(rest);
  if (parts.length === 0) {
    return ["", ""];
  }
  const head = parts[0];
  let tail = rest.trimStart();
  tail = tail.slice(head.length).trimStart();
  return [head, tail];
}

// Strict decimal parse: returns -1 when raw is not a single all-digit word.
function parseCount(raw) {
  const parts = words(raw);
  if (parts.length !== 1) {
    return -1;
  }
  const token = parts[0];
  let value = 0;
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch < "0" || ch > "9") {
      return -1;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 1000000000) {
      return 1000000000;
    }
  }
  return value;
}

module.exports = {
  GROUP_RE,
  isPySpace,
  isBlank,
  splitLines,
  tokenize,
  parseGroup,
  isAlnumToken,
  isNameToken,
  words,
  splitHead,
  parseCount,
};
