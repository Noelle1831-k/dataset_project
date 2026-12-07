"use strict";

const ID_MAX = 16;
const TAG_MAX = 12;

function isBlank(line) {
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch !== " " && ch !== "\t" && ch !== "\r" && ch !== "\n") {
      return false;
    }
  }
  return true;
}

function tokenize(line) {
  const parts = line.split(/\s+/);
  const out = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      out.push(parts[i]);
    }
  }
  return out;
}

function isIdent(text, limit) {
  if (text.length === 0 || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function isId(text) {
  return isIdent(text, ID_MAX);
}

function isTag(text) {
  return isIdent(text, TAG_MAX);
}

function parseInteger(text, lo, hi) {
  if (text.length === 0 || text.length > 10) {
    return { value: 0, ok: false };
  }
  const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
  if (body.length === 0 || body.length > 9) {
    return { value: 0, ok: false };
  }
  for (let i = 0; i < body.length; i += 1) {
    if (body[i] < "0" || body[i] > "9") {
      return { value: 0, ok: false };
    }
  }
  let value = parseInt(body, 10);
  if (text[0] === "-") {
    value = -value;
  }
  if (value < lo || value > hi) {
    return { value: 0, ok: false };
  }
  return { value: value, ok: true };
}

function parseTagFilter(text) {
  if (text === "*") {
    return { tag: "*", ok: true };
  }
  if (isTag(text)) {
    return { tag: text, ok: true };
  }
  return { tag: "", ok: false };
}

module.exports = {
  isBlank,
  tokenize,
  isId,
  isTag,
  parseInteger,
  parseTagFilter,
};
