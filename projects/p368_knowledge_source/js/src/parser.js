"use strict";

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function isDigit(code) {
  return code >= 48 && code <= 57;
}

function isAlpha(code) {
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function validId(token) {
  if (token.length < 1 || token.length > 24) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (!isAlpha(code) && !isDigit(code) && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function validText(token, limit) {
  if (token.length < 1 || token.length > limit) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function lowerAscii(text) {
  let result = "";
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code >= 65 && code <= 90) {
      result += String.fromCharCode(code + 32);
    } else {
      result += text[index];
    }
  }
  return result;
}

function containsText(haystack, needle) {
  return lowerAscii(haystack).includes(needle);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = {
  splitLine,
  parseInteger,
  validId,
  validText,
  lowerAscii,
  containsText,
  inRange,
};
