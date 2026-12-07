"use strict";

const MAX_DATASETS = 16;
const MAX_TOKENS = 64;
const MAX_ADD = 20;
const MAX_HISTORY = 64;
const MAX_K = 64;
const ID_LEN = 12;
const TOKEN_LEN = 16;
const METRICS = ["jaccard", "cosine", "dice"];

function isAlnum(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 48 && code <= 57) || (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function isUnderscore(ch) {
  return ch === "_";
}

function isValidId(text) {
  if (text.length < 1 || text.length > ID_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!(isAlnum(ch) || isUnderscore(ch))) {
      return false;
    }
  }
  return true;
}

function isValidToken(text) {
  if (text.length < 1 || text.length > TOKEN_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!(isAlnum(text[i]) || isUnderscore(text[i]))) {
      return false;
    }
  }
  return true;
}

function parseUint(text) {
  if (text.length < 1 || text.length > 6) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
  }
  return value;
}

function parseMetric(text) {
  for (const name of METRICS) {
    if (text === name) {
      return name;
    }
  }
  return null;
}

function validTokens(tokens) {
  if (tokens.length < 1 || tokens.length > MAX_ADD) {
    return false;
  }
  for (const token of tokens) {
    if (!isValidToken(token)) {
      return false;
    }
  }
  return true;
}

function splitLine(line) {
  return line.split(/\s+/).filter((piece) => piece.length > 0);
}

module.exports = {
  MAX_DATASETS,
  MAX_TOKENS,
  MAX_ADD,
  MAX_HISTORY,
  MAX_K,
  ID_LEN,
  TOKEN_LEN,
  METRICS,
  isAlnum,
  isValidId,
  isValidToken,
  parseUint,
  parseMetric,
  validTokens,
  splitLine,
};
