"use strict";

const MAX_VALUE = 1000000000;
const MIN_VALUE = -1000000000;
const MAX_STEPS = 10000;

function isIdChar(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 48 && code <= 57) || (code >= 65 && code <= 90) ||
    (code >= 97 && code <= 122) || ch === "_" || ch === "-";
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseIntStrict(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  const negative = text[0] === "-";
  const body = negative ? text.slice(1) : text;
  if (body.length === 0 || body.length > 10) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < MIN_VALUE || value > MAX_VALUE) {
    return null;
  }
  return value;
}

function validId(text, limit = 16) {
  if (typeof text !== "string" || text.length < 1 || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isIdChar(text[i])) {
      return false;
    }
  }
  return true;
}

function validName(text) {
  return validId(text, 32);
}

function truncDiv(numerator, denominator) {
  if (denominator <= 0) {
    return 0;
  }
  return Math.trunc(numerator / denominator);
}

function renderErr(code) {
  return `ERR ${code}`;
}

module.exports = {
  MAX_VALUE,
  MIN_VALUE,
  MAX_STEPS,
  tokenize,
  parseIntStrict,
  validId,
  validName,
  truncDiv,
  renderErr,
};
