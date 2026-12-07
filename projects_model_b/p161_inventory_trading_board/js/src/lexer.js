"use strict";

// Line tokenizer plus strict numeric and identifier decoders.
const ID_MAX_LEN = 15;
const MAX_TOKEN_LEN = 12;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isValidId(tok) {
  if (typeof tok !== "string" || tok.length < 1 || tok.length > ID_MAX_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!digit && !upper && !lower && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function parseUint(tok, low, high) {
  if (typeof tok !== "string" || tok.length < 1 || tok.length > MAX_TOKEN_LEN) {
    return null;
  }
  let total = 0;
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    total = total * 10 + (code - 48);
    if (total > high) {
      return null;
    }
  }
  if (total < low) {
    return null;
  }
  return total;
}

function upperToken(tok) {
  // ASCII-only normalisation mirrors the Python and C ports.
  let out = "";
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code >= 97 && code <= 122) {
      out += String.fromCharCode(code - 32);
    } else {
      out += tok.charAt(i);
    }
  }
  return out;
}

module.exports = { tokenize, isValidId, parseUint, upperToken };
