"use strict";

const LANGS = ["py", "js", "cpp", "c", "java", "go", "rust", "ts"];
const MAX_TITLE = 64;

function isToken(text) {
  if (!text || text.length > MAX_TITLE) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95 || code === 45)) {
      return false;
    }
  }
  return true;
}

function parseInteger(text, low, high) {
  if (!text || !/^[+-]?\d+$/.test(text)) {
    return [null, "VALUE"];
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    return [null, "VALUE"];
  }
  return [value, null];
}

function parseLang(text, wildcard) {
  if (wildcard && text === "*") {
    return ["*", null];
  }
  if (!LANGS.includes(text)) {
    return [null, "VALUE"];
  }
  return [text, null];
}

function splitLine(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  return parts.length === 0 ? null : parts;
}

function commandName(parts) {
  return parts === null ? null : parts[0].toUpperCase();
}

module.exports = {
  LANGS,
  MAX_TITLE,
  isToken,
  parseInteger,
  parseLang,
  splitLine,
  commandName,
};
