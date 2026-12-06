"use strict";

const DIGITS = "0123456789";
const ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  const parts = trimmed.split(/\s+/);
  const tokens = [];
  for (const part of parts) {
    if (part.length > 0) {
      tokens.push(part);
    }
  }
  return tokens;
}

function isDigitText(text) {
  if (!text || text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!DIGITS.includes(text[i])) {
      return false;
    }
  }
  return true;
}

function parseInteger(token) {
  if (!token || token.length === 0) {
    return null;
  }
  let body = token;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (!isDigitText(body)) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    value = value * 10 + (body.charCodeAt(i) - 48);
  }
  return sign * value;
}

function isIdent(token, maxLen) {
  if (!token || token.length === 0 || token.length > maxLen) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (!ID_CHARS.includes(token[i])) {
      return false;
    }
  }
  return token[0] !== "_";
}

function parseDegrees(token) {
  if (!token || token.length === 0) {
    return null;
  }
  const values = [];
  const chunks = token.split(",");
  for (const chunk of chunks) {
    const num = parseInteger(chunk);
    if (num === null) {
      return null;
    }
    values.push(num);
  }
  return values;
}

function checkDegrees(values) {
  if (values.length < 3 || values.length > 8) {
    return false;
  }
  if (values[0] !== 0) {
    return false;
  }
  let prev = values[0];
  for (let i = 1; i < values.length; i += 1) {
    const cur = values[i];
    if (cur < 0 || cur > 11) {
      return false;
    }
    if (cur <= prev) {
      return false;
    }
    prev = cur;
  }
  return true;
}

module.exports = {
  tokenize,
  isDigitText,
  parseInteger,
  isIdent,
  parseDegrees,
  checkDegrees,
};
