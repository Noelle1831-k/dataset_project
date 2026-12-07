// Line tokenizer and typed field decoders for the Speed Shift CLI.
'use strict';

const ID_MAX = 12;
const ID_EXTRA = new Set(['_', '-']);

function isAlphaNumeric(ch) {
  if (ch >= 'a' && ch <= 'z') return true;
  if (ch >= 'A' && ch <= 'Z') return true;
  return ch >= '0' && ch <= '9';
}

function tokenize(line) {
  if (typeof line !== 'string') return [];
  const text = line.trim();
  if (text.length === 0) return [];
  return text.split(/\s+/);
}

function isValidId(text) {
  if (typeof text !== 'string') return false;
  if (text.length < 1 || text.length > ID_MAX) return false;
  for (const ch of text) {
    if (!isAlphaNumeric(ch) && !ID_EXTRA.has(ch)) return false;
  }
  return true;
}

function decodeInt(text) {
  if (typeof text !== 'string' || text.length === 0) return null;
  const signed = text[0] === '+' || text[0] === '-';
  const body = signed ? text.slice(1) : text;
  if (body.length === 0) return null;
  for (const ch of body) {
    if (ch < '0' || ch > '9') return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) return null;
  return value;
}

function decodeBounded(text, lo, hi) {
  const value = decodeInt(text);
  if (value === null) return null;
  if (value < lo || value > hi) return null;
  return value;
}

function splitCsv(text) {
  if (typeof text !== 'string' || text.length === 0) return null;
  const parts = text.split(',');
  if (parts.length === 0) return null;
  for (const part of parts) {
    if (part.length === 0) return null;
  }
  return parts;
}

module.exports = { ID_MAX, tokenize, isValidId, decodeInt, decodeBounded, splitCsv };
