"use strict";

const MAX_ID = 1000000000;
const MIN_SCORE = -1000;
const MAX_SCORE = 1000;
const TEXT_RE = /^[A-Za-z0-9_.-]{1,32}$/;

function splitTokens(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseStrictInt(token) {
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseId(token) {
  const value = parseStrictInt(token);
  if (value === null || value < 1 || value > MAX_ID) {
    return null;
  }
  return value;
}

function parseScore(token) {
  const value = parseStrictInt(token);
  if (value === null || value < MIN_SCORE || value > MAX_SCORE) {
    return null;
  }
  return value;
}

function parsePositive(token) {
  const value = parseStrictInt(token);
  if (value === null || value < 1 || value > 1000000) {
    return null;
  }
  return value;
}

function validText(token) {
  return TEXT_RE.test(token);
}

function parseNoteFields(tokens) {
  const id = parseId(tokens[0]);
  if (id === null) {
    return { fields: null, error: "ERR ID" };
  }
  if (!validText(tokens[1])) {
    return { fields: null, error: "ERR TITLE" };
  }
  if (!validText(tokens[2])) {
    return { fields: null, error: "ERR TAG" };
  }
  const score = parseScore(tokens[3]);
  if (score === null) {
    return { fields: null, error: "ERR SCORE" };
  }
  return { fields: [id, tokens[1], tokens[2], score], error: null };
}

module.exports = { splitTokens, parseStrictInt, parseId, parseScore, parsePositive, validText, parseNoteFields };
