"use strict";
function tokenize(line) { return line.trim().split(/\s+/).filter((x) => x.length > 0); }
function commandToken(text) {
  if (!/^[A-Za-z]{1,12}$/.test(text)) return null;
  return text.toUpperCase();
}
function asciiId(text) {
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(text)) return null;
  return text;
}
function asciiWord(text, limit = 16) {
  if (!new RegExp(`^[A-Za-z]{1,${limit}}$`).test(text)) return null;
  return text.toLowerCase();
}
function parseInteger(text, low, high) {
  if (!/^\d+$/.test(text)) return null;
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}
module.exports = { tokenize, commandToken, asciiId, asciiWord, parseInteger };
