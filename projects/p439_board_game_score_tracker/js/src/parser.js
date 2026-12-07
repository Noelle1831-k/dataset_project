"use strict";

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function allDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseIntStrict(token, low, high) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let sign = 1;
  let body = token;
  if (token[0] === "-" || token[0] === "+") {
    if (token[0] === "-") {
      sign = -1;
    }
    body = token.slice(1);
  }
  if (!allDigits(body)) {
    return null;
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validName(token, limit) {
  if (typeof token !== "string" || token.length === 0 || token.length > limit) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    const code = token.charCodeAt(index);
    if (code > 127) {
      return false;
    }
    const digit = ch >= "0" && ch <= "9";
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    if (!(digit || upper || lower || ch === "_")) {
      return false;
    }
  }
  return true;
}

module.exports = { tokenize, allDigits, parseIntStrict, validName };
