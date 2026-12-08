"use strict";
// Strict lexical helpers shared by every command handler.

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseKv(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1]) {
      throw new Error("syntax");
    }
    if (Object.prototype.hasOwnProperty.call(pairs, pieces[0])) {
      throw new Error("syntax");
    }
    pairs[pieces[0]] = pieces[1];
  }
  return pairs;
}

function boundedInt(text, low, high) {
  if (!/^-?\d+$/.test(text)) throw new Error("syntax");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new Error("range");
  }
  return value;
}

function tokenId(text) {
  if (text.length < 1 || text.length > 16 || !/^[A-Za-z0-9_]+$/.test(text)) {
    throw new Error("range");
  }
  return text;
}

function exactKeys(pairs, required = [], optional = []) {
  const allowed = new Set([...required, ...optional]);
  const names = Object.keys(pairs);
  if (names.some((name) => !allowed.has(name))) throw new Error("syntax");
  if (required.some((name) => !(name in pairs))) throw new Error("syntax");
  return pairs;
}

module.exports = { tokenize, parseKv, boundedInt, tokenId, exactKeys };
