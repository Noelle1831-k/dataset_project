"use strict";

const MAX_TOKEN = 15;
const MAX_INT = 1000000000;
const TYPE_CODES = ["INF", "ARC", "CAV"];

function isSpace(ch) {
  return ch === " " || ch === "\t" || ch === "\r" || ch === "\n";
}

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (isSpace(ch)) {
      if (current !== "") {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    tokens.push(current);
  }
  return tokens;
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let sign = 1;
  let body = token;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body === "" || body.length > 10) {
    return null;
  }
  let total = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    total = total * 10 + (code - 48);
  }
  const value = sign * total;
  if (value > MAX_INT || value < -MAX_INT) {
    return null;
  }
  return value;
}

function parseNonNegative(token) {
  const value = parseInteger(token);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function isAsciiAlnum(ch) {
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  return false;
}

function validId(token) {
  if (token === undefined || token === null || token === "") {
    return false;
  }
  if (token.length > MAX_TOKEN) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (!isAsciiAlnum(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function knownType(token) {
  for (let i = 0; i < TYPE_CODES.length; i += 1) {
    if (TYPE_CODES[i] === token) {
      return TYPE_CODES[i];
    }
  }
  return null;
}

function error(code) {
  return "ERR " + code;
}

module.exports = {
  MAX_TOKEN,
  MAX_INT,
  TYPE_CODES,
  tokenize,
  parseInteger,
  parseNonNegative,
  validId,
  knownType,
  error,
};
