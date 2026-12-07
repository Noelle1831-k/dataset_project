"use strict";
// Strict scalar decoding and command-line token helpers.

function tokenize(line) {
  const text = line.trim();
  if (!text) return { tokens: null, error: "ERR SYNTAX empty line" };
  return { tokens: text.split(/\s+/), error: null };
}

function decodeInt(text, low, high, label) {
  if (!/^-?[0-9]+$/.test(text || "")) {
    return { value: null, error: `ERR SYNTAX ${label} expected integer` };
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    return { value: null, error: `ERR RANGE ${label} outside ${low}..${high}` };
  }
  return { value, error: null };
}

function validName(text, limit = 16) {
  return typeof text === "string" && /^[A-Za-z0-9_]{1,16}$/.test(text) && text.length <= limit;
}

function upperWord(text, allowed) {
  const word = (text || "").toUpperCase();
  if (!allowed.includes(word)) {
    return { word: null, error: "ERR SYNTAX expected " + allowed.join("|") };
  }
  return { word, error: null };
}

function need(tokens, count, usage) {
  return tokens.length === count ? null : "ERR SYNTAX " + usage;
}

module.exports = { tokenize, decodeInt, validName, upperWord, need };
