"use strict";

const MAX_ID_LEN = 24;
const MAX_AGENT_LEN = 16;
const MAX_SUBJECT_LEN = 40;
const STATES = ["OPEN", "PENDING", "RESOLVED", "CLOSED"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^-?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validCode(text, maxLen) {
  if (typeof text !== "string" || text.length < 1 || text.length > maxLen) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    const digit = code >= 48 && code <= 57;
    const glue = code === 95 || code === 45;
    if (!(lower || upper || digit || glue)) {
      return false;
    }
  }
  return true;
}

function validState(text) {
  return STATES.indexOf(text) >= 0;
}

function parsePriority(text) {
  return parseInteger(text, 1, 5);
}

function parseMinutes(text) {
  return parseInteger(text, 0, 1000000);
}

function parseK(text) {
  return parseInteger(text, 1, 100);
}

function makeSubject(words) {
  if (words.length === 0) {
    return "-";
  }
  let joined = words.join("_");
  if (joined.length > MAX_SUBJECT_LEN) {
    joined = joined.slice(0, MAX_SUBJECT_LEN);
  }
  return joined;
}

module.exports = {
  MAX_ID_LEN,
  MAX_AGENT_LEN,
  MAX_SUBJECT_LEN,
  STATES,
  tokenize,
  parseInteger,
  validCode,
  validState,
  parsePriority,
  parseMinutes,
  parseK,
  makeSubject,
};
