'use strict';
// Line tokenizer and strict scalar decoders for ScheduleSync.

const MAX_NUMBER = 1000000000;

function splitTokens(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function parsePairs(tokens) {
  const pairs = Object.create(null);
  for (const token of tokens) {
    const at = token.indexOf('=');
    if (at < 1 || at === token.length - 1) {
      return null;
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return null;
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseUint(text) {
  if (typeof text !== 'string' || text.length === 0 || text.length > 12) {
    return null;
  }
  if (!/^[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value > MAX_NUMBER) {
    return null;
  }
  return value;
}

function validToken(text, limit) {
  if (typeof text !== 'string' || text.length === 0 || text.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

module.exports = { splitTokens, parsePairs, parseUint, validToken };
