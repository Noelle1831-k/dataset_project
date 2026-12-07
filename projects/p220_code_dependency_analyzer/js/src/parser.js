"use strict";

const MAX_ID = 1000000000;
const MAX_LOC = 10000000;
const KINDS = ["module", "class", "function"];

function tokenize(line) {
  const tokens = [];
  const chunks = line.split(/\s+/);
  for (const chunk of chunks) {
    if (chunk.length > 0) {
      tokens.push(chunk);
    }
  }
  return tokens;
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let sign = 1;
  let body = text;
  if (text.length > 1 && (text[0] === "+" || text[0] === "-")) {
    sign = text[0] === "-" ? -1 : 1;
    body = text.slice(1);
  }
  if (body === "") {
    return null;
  }
  let total = 0;
  for (let index = 0; index < body.length; index += 1) {
    const ch = body[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    total = total * 10 + (ch.charCodeAt(0) - 48);
    if (total > 10000000000) {
      return null;
    }
  }
  return sign * total;
}

function parsePositive(text, limit) {
  const value = parseInteger(text);
  if (value === null || value < 1 || value > limit) {
    return null;
  }
  return value;
}

function parseLoc(text) {
  const value = parseInteger(text);
  if (value === null || value < 0 || value > MAX_LOC) {
    return null;
  }
  return value;
}

function parseKind(text) {
  for (const kind of KINDS) {
    if (text === kind) {
      return kind;
    }
  }
  return null;
}

function validChar(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  return ch === "_" || ch === "." || ch === "-";
}

function isName(text) {
  if (text === undefined || text === null || text.length < 1 || text.length > 32) {
    return false;
  }
  for (const ch of text) {
    if (!validChar(ch)) {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_ID,
  MAX_LOC,
  KINDS,
  tokenize,
  parseInteger,
  parsePositive,
  parseLoc,
  parseKind,
  isName,
};
