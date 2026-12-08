"use strict";

const MAX_ID_LEN = 16;
const MAX_ZONE_LEN = 12;
const INT_ABS_LIMIT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/).filter((token) => token.length > 0);
}

function commandParts(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { command: null, args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parseInteger(token) {
  if (token.length === 0 || token.length > 12) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value) || Math.abs(value) > INT_ABS_LIMIT) {
    return null;
  }
  return value;
}

function asciiWord(value, minLength, maxLength) {
  if (value.length < minLength || value.length > maxLength) {
    return false;
  }
  for (let i = 0; i < value.length; i += 1) {
    const code = value.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const digit = code >= 48 && code <= 57;
    const dash = code === 45;
    const underscore = code === 95;
    if (!lower && !digit && !dash && !underscore) {
      return false;
    }
  }
  return true;
}

function cleanId(token) {
  const id = token.toLowerCase();
  return asciiWord(id, 1, MAX_ID_LEN) ? id : null;
}

function cleanZone(token) {
  const zone = token.toLowerCase();
  if (zone.length < 1 || zone.length > MAX_ZONE_LEN) {
    return null;
  }
  for (let i = 0; i < zone.length; i += 1) {
    const code = zone.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const digit = code >= 48 && code <= 57;
    if (!lower && !digit && code !== 45) {
      return null;
    }
  }
  return zone;
}

function parsePairs(tokens, allowed) {
  const pairs = {};
  for (let i = 0; i < tokens.length; i += 1) {
    const token = tokens[i];
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[1] === "") {
      return { pairs: null, error: "BAD_KEY" };
    }
    const key = pieces[0].toLowerCase();
    if (!allowed.includes(key) || Object.hasOwn(pairs, key)) {
      return { pairs: null, error: "BAD_KEY" };
    }
    pairs[key] = pieces[1];
  }
  return { pairs, error: null };
}

module.exports = {
  tokenize,
  commandParts,
  parseInteger,
  cleanId,
  cleanZone,
  parsePairs,
};
