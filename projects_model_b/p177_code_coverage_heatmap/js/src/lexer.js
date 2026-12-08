"use strict";

const MAX_TOKENS = 8;
const ID_PATTERN = /^[A-Za-z0-9_-]{1,32}$/;
const PATH_PATTERN = /^[A-Za-z0-9._/-]{1,80}$/;

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) return [];
  return trimmed.split(/\s+/).slice(0, MAX_TOKENS + 1);
}

function validIdentifier(text) {
  return ID_PATTERN.test(text);
}

function validPath(text) {
  return PATH_PATTERN.test(text);
}

function parseUint(text, low, high) {
  if (!/^[0-9]+$/.test(text)) return null;
  let value = 0;
  for (let index = 0; index < text.length; index += 1) {
    value = value * 10 + (text.charCodeAt(index) - 48);
    if (value > high) return null;
  }
  return value >= low ? value : null;
}

function commandOf(tokens) {
  if (!tokens || tokens.length === 0) return null;
  return tokens[0].toUpperCase();
}

function validIdPathTokens(tokens) {
  if (!tokens || tokens.length < 2) return false;
  return validIdentifier(tokens[0]) && validPath(tokens[1]);
}

module.exports = { tokenize, validIdentifier, validPath, parseUint, commandOf, validIdPathTokens };
