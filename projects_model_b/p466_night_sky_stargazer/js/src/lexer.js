"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function fail(code) {
  throw new ProtocolError(code);
}

function isIntText(text) {
  if (typeof text !== "string" || text.length === 0) return false;
  const start = text[0] === "+" || text[0] === "-" ? 1 : 0;
  if (start === text.length) return false;
  for (let i = start; i < text.length; i += 1) {
    if (text[i] < "0" || text[i] > "9") return false;
  }
  return true;
}

function parseInteger(text, low, high) {
  if (!isIntText(text)) fail("BAD_VALUE");
  const value = Number(text);
  if (!Number.isInteger(value) || value < low || value > high) fail("BAD_VALUE");
  return value;
}

function parseIdentifier(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 16) fail("BAD_ID");
  for (const ch of text) {
    const valid = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")
      || (ch >= "0" && ch <= "9") || ch === "_";
    if (!valid) fail("BAD_ID");
  }
  return text;
}

function parseName(text, allowDash = false, maxLen = 20) {
  if (!text || text.length > maxLen) fail("BAD_VALUE");
  const normalized = text.toUpperCase();
  for (const ch of normalized) {
    const valid = (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9")
      || ch === "_" || (allowDash && ch === "-");
    if (!valid) fail("BAD_VALUE");
  }
  return normalized;
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function splitPair(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) fail("SYNTAX");
  return [token.slice(0, at).toLowerCase(), token.slice(at + 1)];
}

module.exports = {
  ProtocolError, fail, isIntText, parseInteger, parseIdentifier,
  parseName, tokenize, splitPair,
};
