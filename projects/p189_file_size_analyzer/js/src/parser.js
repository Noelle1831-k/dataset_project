"use strict";

const MAX_ID_LEN = 16;
const MAX_PATH_LEN = 200;
const MAX_SIZE = 1000000000000;
const MAX_COUNT = 1000000000;

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isAlnum(ch) {
  return isDigit(ch) || isAlpha(ch);
}

function tokenize(line) {
  const parts = [];
  let current = "";
  let started = false;
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (started) {
        parts.push(current);
        current = "";
        started = false;
      }
    } else {
      current += ch;
      started = true;
    }
  }
  if (started) {
    parts.push(current);
  }
  return parts;
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let index = 0;
  if (text[0] === "-") {
    index = 1;
  }
  if (index >= text.length) {
    return null;
  }
  while (index < text.length) {
    if (!isDigit(text[index])) {
      return null;
    }
    index += 1;
  }
  return parseInt(text, 10);
}

function parseSize(text) {
  const value = parseInteger(text);
  if (value === null || value < 0 || value > MAX_SIZE) {
    return null;
  }
  return value;
}

function parseCount(text) {
  const value = parseInteger(text);
  if (value === null || value < 0 || value > MAX_COUNT) {
    return null;
  }
  return value;
}

function validId(text) {
  if (text.length === 0 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (const ch of text) {
    if (!(isAlnum(ch) || ch === "_" || ch === "." || ch === "-")) {
      return false;
    }
  }
  return true;
}

function validPath(text) {
  if (text.length === 0 || text.length > MAX_PATH_LEN) {
    return false;
  }
  if (text === "/") {
    return false;
  }
  for (const ch of text) {
    if (!(isAlnum(ch) || ch === "." || ch === "_" || ch === "/" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function extOf(path) {
  const slash = path.lastIndexOf("/");
  const base = slash >= 0 ? path.slice(slash + 1) : path;
  const dot = base.lastIndexOf(".");
  if (dot <= 0) {
    return "(none)";
  }
  const raw = base.slice(dot + 1);
  if (!raw) {
    return "(none)";
  }
  let out = "";
  for (const ch of raw) {
    if (ch >= "A" && ch <= "Z") {
      out += String.fromCharCode(ch.charCodeAt(0) + 32);
    } else {
      out += ch;
    }
  }
  return out;
}

module.exports = {
  MAX_SIZE,
  tokenize,
  parseInteger,
  parseSize,
  parseCount,
  validId,
  validPath,
  extOf,
};
