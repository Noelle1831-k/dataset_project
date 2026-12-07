"use strict";

// Tokenizer plus strict integer and identifier validation.
const MAX_TOKEN_LEN = 31;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isAlphaNumeric(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
}

function isName(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > MAX_TOKEN_LEN) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    if (!isAlphaNumeric(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function parseInteger(token, low, high) {
  if (token === undefined || token === null || token.length === 0 || token.length > 12) {
    return null;
  }
  let sign = 1;
  let body = token;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let index = 0; index < body.length; index += 1) {
    const ch = body[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = sign * parseInt(body, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function arity(tokens, expected) {
  return tokens.length === expected;
}

function joinIds(ids) {
  if (ids.length === 0) {
    return "-";
  }
  return ids.join(",");
}

module.exports = { MAX_TOKEN_LEN, tokenize, isName, parseInteger, commandOf, arity, joinIds };
