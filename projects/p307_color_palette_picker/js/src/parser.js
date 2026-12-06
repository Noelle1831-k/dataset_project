"use strict";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
const HEX_DIGITS = "0123456789abcdef";

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function isIdentifier(token) {
  if (!token || token.length > 16) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (ID_CHARS.indexOf(token[i]) < 0) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(token, low, high) {
  if (!token) {
    return null;
  }
  let body = token;
  if (token[0] === "+" || token[0] === "-") {
    body = token.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function digitValue(ch) {
  const code = ch.charCodeAt(0);
  if (code >= 48 && code <= 57) {
    return code - 48;
  }
  if (code >= 97 && code <= 102) {
    return code - 87;
  }
  if (code >= 65 && code <= 70) {
    return code - 55;
  }
  return -1;
}

function parseHex(token) {
  const body = token.startsWith("#") ? token.slice(1) : token;
  if (body.length !== 6) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    if (digitValue(body[i]) < 0) {
      return null;
    }
  }
  return [
    digitValue(body[0]) * 16 + digitValue(body[1]),
    digitValue(body[2]) * 16 + digitValue(body[3]),
    digitValue(body[4]) * 16 + digitValue(body[5]),
  ];
}

function toHexPair(value) {
  let clamped = value;
  if (clamped < 0) {
    clamped = 0;
  }
  if (clamped > 255) {
    clamped = 255;
  }
  return HEX_DIGITS[clamped >> 4] + HEX_DIGITS[clamped & 15];
}

function formatHex(color) {
  return "#" + toHexPair(color[0]) + toHexPair(color[1]) + toHexPair(color[2]);
}

function truncDiv(numerator, denominator) {
  if (denominator <= 0) {
    return 0;
  }
  const magnitude = Math.floor(Math.abs(numerator) / denominator);
  return numerator >= 0 ? magnitude : -magnitude;
}

module.exports = {
  tokenize,
  isIdentifier,
  parseIntStrict,
  parseHex,
  formatHex,
  truncDiv,
};
