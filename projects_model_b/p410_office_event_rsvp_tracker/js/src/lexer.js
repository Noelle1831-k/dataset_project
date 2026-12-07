"use strict";

const STATUS_VALUES = ["no", "wait", "yes"];
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

function splitLine(line) {
  const stripped = line.trim();
  return stripped.length === 0 ? [] : stripped.split(/\s+/);
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) return null;
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key)) return null;
    pairs[key] = value;
  }
  return pairs;
}

function parseInteger(text, lower, upper) {
  if (typeof text !== "string" || text.length === 0) return null;
  if (!/^-?[0-9]+$/.test(text)) return null;
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < lower || value > upper) return null;
  return value;
}

function validId(text) {
  if (!text || text.length > 16) return false;
  for (const char of text) if (!ID_CHARS.includes(char)) return false;
  return true;
}

function validStatus(text) {
  return STATUS_VALUES.includes(text);
}

function requireKeys(pairs, allowed) {
  if (!pairs) return false;
  const keys = Object.keys(pairs);
  if (keys.length !== allowed.length) return false;
  return allowed.every((key) => Object.prototype.hasOwnProperty.call(pairs, key));
}

module.exports = { splitLine, parsePairs, parseInteger, validId, validStatus, requireKeys };
