"use strict";
const FRAMES = ["NONE", "OAK", "GOLD", "FILM", "LINEN"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter(Boolean);
}

function validId(value) {
  return value.length >= 1 && value.length <= 16 && /^[A-Za-z0-9_-]+$/.test(value);
}

function decodeInt(token, low, high) {
  if (!/^[+-]?\d+$/.test(token)) return null;
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function decodeChoice(value, choices) {
  const upper = value.toUpperCase();
  return choices.includes(upper) ? upper : null;
}

function decodeField(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) return [null, null];
  return [token.slice(0, at).toLowerCase(), token.slice(at + 1)];
}

module.exports = { FRAMES, tokenize, validId, decodeInt, decodeChoice, decodeField };
