"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/).filter((word) => word.length > 0);
}

function parseInteger(text) {
  if (!text || !/^-?\d+$/.test(text)) {
    return null;
  }
  return Number(text);
}

function validId(text) {
  return /^[A-Za-z0-9_-]{1,24}$/.test(text);
}

function validKey(text) {
  return /^[a-z_]+$/.test(text);
}

function parsePairs(words) {
  const pairs = {};
  for (const word of words) {
    const first = word.indexOf("=");
    const last = word.lastIndexOf("=");
    if (first < 1 || first !== last || last === word.length - 1) {
      return null;
    }
    const key = word.slice(0, first);
    const value = word.slice(first + 1);
    if (!validKey(key) || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return null;
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseRequest(line) {
  const words = tokenize(line);
  if (words.length === 0) {
    return { ok: true, command: "", pairs: {} };
  }
  const pairs = parsePairs(words.slice(1));
  if (pairs === null) {
    return { ok: false, command: "", pairs: {} };
  }
  return { ok: true, command: words[0].toUpperCase(), pairs };
}

module.exports = { tokenize, parseInteger, validId, validKey, parsePairs, parseRequest };
