"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let start = 0;
  if (text[0] === "+") {
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let sign = 1;
  if (text[start] === "-") {
    sign = -1;
    start += 1;
  }
  if (start >= text.length) {
    return null;
  }
  let total = 0;
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    total = total * 10 + (code - 48);
  }
  const value = total * sign;
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function commandKey(tokens) {
  return tokens.length > 0 ? tokens[0].toUpperCase() : "";
}

function validName(text) {
  return typeof text === "string" && /^[A-Za-z0-9_]+$/.test(text) &&
    text.length > 0 && text.length <= 24;
}

module.exports = { tokenize, parseInteger, commandKey, validName };
