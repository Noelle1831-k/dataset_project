"use strict";

// Token decoding and strict scalar validation for the route protocol.
const MAX_NAME = 16;

function isLetter(ch) {
  return (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function validName(text) {
  if (!text || text.length > MAX_NAME || !isLetter(text[0])) return false;
  for (let i = 1; i < text.length; i += 1) {
    const ch = text[i];
    if (!(isLetter(ch) || isDigit(ch) || ch === "_")) return false;
  }
  return true;
}

function parseInteger(text, low, high) {
  if (!text) return null;
  const body = text[0] === "+" ? text.slice(1) : text;
  if (!body) return null;
  for (let i = 0; i < body.length; i += 1) {
    if (!isDigit(body[i])) return null;
  }
  const value = Number(body);
  if (!Number.isFinite(value) || value < low || value > high) return null;
  return value;
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed ? trimmed.split(/\s+/) : [];
}

function decodePair(token) {
  const at = token.indexOf("=");
  if (at < 0) return null;
  const key = token.slice(0, at);
  const value = token.slice(at + 1);
  if (!key || !value || value.indexOf("=") >= 0) return null;
  return { key, value };
}

function decodeFields(tokens, allowed) {
  const fields = {};
  for (const token of tokens) {
    const pair = decodePair(token);
    if (!pair) return { fields: null, error: "BAD_ARG" };
    if (!allowed.includes(pair.key)) return { fields: null, error: "BAD_FIELD" };
    if (Object.prototype.hasOwnProperty.call(fields, pair.key)) {
      return { fields: null, error: "BAD_ARG" };
    }
    fields[pair.key] = pair.value;
  }
  return { fields, error: null };
}

module.exports = { validName, parseInteger, tokenize, decodeFields };
