"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parsePairs(tokens) {
  const pairs = {};
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      return null;
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return null;
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseUint(text, low = 0, high = null) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low) {
    return null;
  }
  if (high !== null && value > high) {
    return null;
  }
  return value;
}

function validName(text, low = 1, high = 20) {
  if (typeof text !== "string" || text.length < low || text.length > high) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function parseCommand(tokens) {
  if (!tokens.length || !tokens[0]) {
    return { command: null, tail: [] };
  }
  return { command: tokens[0].toUpperCase(), tail: tokens.slice(1) };
}

module.exports = { tokenize, parsePairs, parseUint, validName, parseCommand };
