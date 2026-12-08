"use strict";

function tokenize(line) {
  // Split protocol text into non-empty whitespace-delimited tokens.
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function decodeInt(text, low, high) {
  // Strict base-10 decoder shared by every numeric request field.
  if (typeof text !== "string" || text.length === 0) return null;
  if (!/^[0-9]+$/.test(text)) return null;
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function parsePairs(parts) {
  // Decode key=value tokens and reject duplicates or bare words.
  const pairs = {};
  for (const token of parts) {
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) return null;
    const key = token.slice(0, split).toLowerCase();
    if (Object.prototype.hasOwnProperty.call(pairs, key)) return null;
    pairs[key] = token.slice(split + 1);
  }
  return pairs;
}

function decodeRequest(line) {
  // Return a command object, or null when the line is blank/comment-only.
  const parts = tokenize(line);
  if (parts.length === 0) return null;
  const command = parts[0].toUpperCase();
  if (parts.length === 1) return { command, pairs: {} };
  const pairs = parsePairs(parts.slice(1));
  if (pairs === null) return { command, pairs: null };
  return { command, pairs };
}

function validateKeys(pairs, required, optional = []) {
  // Confirm required keys while rejecting all unknown keys.
  if (pairs === null) return false;
  const allowed = new Set([...required, ...optional]);
  const keys = Object.keys(pairs);
  if (keys.some((key) => !allowed.has(key))) return false;
  return required.every((key) => Object.prototype.hasOwnProperty.call(pairs, key));
}

module.exports = { tokenize, decodeInt, parsePairs, decodeRequest, validateKeys };
