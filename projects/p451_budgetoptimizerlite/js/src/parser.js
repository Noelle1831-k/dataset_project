"use strict";

const MIN_AMOUNT = 0;
const MAX_AMOUNT = 100000000;
const MIN_PRIO = 1;
const MAX_PRIO = 100;
const MAX_STEPS = 64;
const MAX_HISTORY = 128;

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

function tokenize(line) {
  const tokens = [];
  let i = 0;
  const n = line.length;
  while (i < n) {
    const c = line[i];
    if (c === " " || c === "\t" || c === "\r") {
      i += 1;
      continue;
    }
    const start = i;
    while (i < n && line[i] !== " " && line[i] !== "\t" && line[i] !== "\r") {
      i += 1;
    }
    tokens.push(line.slice(start, i));
  }
  return tokens;
}

function isBlank(line) {
  return tokenize(line).length === 0;
}

function isComment(line) {
  const toks = tokenize(line);
  if (toks.length === 0) {
    return false;
  }
  return toks[0].startsWith("#");
}

function parseId(text) {
  if (!text || text.length > 24) {
    return [null, "ID"];
  }
  for (const ch of text) {
    if (!ID_CHARS.includes(ch)) {
      return [null, "ID"];
    }
  }
  return [text, null];
}

function parseKind(text) {
  const low = text.toLowerCase();
  if (low === "income") {
    return ["income", null];
  }
  if (low === "expense") {
    return ["expense", null];
  }
  return [null, "KIND"];
}

function parseInt10(text) {
  if (!text) {
    return null;
  }
  let start = 0;
  if (text[0] === "+") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > MAX_AMOUNT) {
      return null;
    }
  }
  return value;
}

function parseAmount(text) {
  const value = parseInt10(text);
  if (value === null || value < MIN_AMOUNT || value > MAX_AMOUNT) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function parsePrio(text) {
  const value = parseInt10(text);
  if (value === null || value < MIN_PRIO || value > MAX_PRIO) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function parseCount(text, upper) {
  let value = null;
  if (text) {
    let ok = true;
    for (let i = 0; i < text.length; i += 1) {
      const ch = text[i];
      if (ch < "0" || ch > "9") {
        ok = false;
        break;
      }
    }
    if (ok) {
      value = Number(text);
    }
  }
  if (value === null) {
    return [null, "ARG"];
  }
  if (value < 1 || value > upper) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function parseCat(text) {
  if (!text || text.length > 24) {
    return [null, "ID"];
  }
  for (const ch of text) {
    if (!ID_CHARS.includes(ch)) {
      return [null, "ID"];
    }
  }
  return [text, null];
}

function parseSelector(text) {
  const low = text.toLowerCase();
  if (low === "all" || low === "*") {
    return ["ALL", null];
  }
  if (low === "income" || low === "expense") {
    return [low, null];
  }
  return [null, "KIND"];
}

module.exports = {
  MIN_AMOUNT,
  MAX_AMOUNT,
  MIN_PRIO,
  MAX_PRIO,
  MAX_STEPS,
  MAX_HISTORY,
  tokenize,
  isBlank,
  isComment,
  parseId,
  parseKind,
  parseInt10,
  parseAmount,
  parsePrio,
  parseCount,
  parseCat,
  parseSelector,
};
