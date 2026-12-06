"use strict";

const MAX_NAME = 16;

function splitTokens(line) {
  const tokens = [];
  let buf = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (buf.length > 0) {
        tokens.push(buf);
        buf = "";
      }
    } else {
      buf += ch;
    }
  }
  if (buf.length > 0) {
    tokens.push(buf);
  }
  return tokens;
}

function upperWord(text) {
  let out = "";
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code >= 97 && code <= 122) {
      out += String.fromCharCode(code - 32);
    } else {
      out += text[i];
    }
  }
  return out;
}

function isDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(text, lo, hi) {
  if (!isDigits(text)) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    value = value * 10 + (text.charCodeAt(i) - 48);
    if (value > hi) {
      return null;
    }
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function validName(text) {
  if (text.length === 0 || text.length > MAX_NAME) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const alpha = (code >= 97 && code <= 122) || (code >= 65 && code <= 90);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && code !== 95) {
      return false;
    }
  }
  return true;
}

module.exports = { splitTokens, upperWord, isDigits, parseIntStrict, validName };
