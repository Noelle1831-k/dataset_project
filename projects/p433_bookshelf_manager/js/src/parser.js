"use strict";

function splitWords(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(text, low, high) {
  if (text.length === 0) {
    return null;
  }
  let value = 0;
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > high) {
      return null;
    }
  }
  if (value < low) {
    return null;
  }
  return value;
}

function validName(text) {
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const code = text.charCodeAt(index);
    const letter = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!letter && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function joinFrom(tokens, start) {
  return tokens.slice(start).join(" ");
}

module.exports = { splitWords, parseUint, validName, joinFrom };
