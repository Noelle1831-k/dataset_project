"use strict";

const LABEL_RE = /^[A-Za-z0-9._-]+$/;
const MAX_NAME_LEN = 32;
const MAX_DIR_LEN = 24;
const MAX_SIZE = 1000000000;
const MAX_TOP = 100000;
const MAX_UNDO = 10000;

function tokenize(line) {
  const cleaned = line.trim();
  if (cleaned === "") {
    return [];
  }
  return cleaned.split(/\s+/);
}

function validLabel(text, limit) {
  if (!text || text.length > limit) {
    return false;
  }
  return LABEL_RE.test(text);
}

function parseUint(token) {
  if (!token || token.length > 12) {
    return null;
  }
  if (!/^[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value > MAX_SIZE) {
    return null;
  }
  return value;
}

function parseCount(token, limit) {
  const value = parseUint(token);
  if (value === null || value < 1 || value > limit) {
    return null;
  }
  return value;
}

function parseName(token) {
  return validLabel(token, MAX_NAME_LEN) ? token : null;
}

function parseDir(token) {
  return validLabel(token, MAX_DIR_LEN) ? token : null;
}

function classify(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return { verb: "", args: [] };
  }
  return { verb: parts[0], args: parts.slice(1) };
}

module.exports = {
  tokenize,
  validLabel,
  parseUint,
  parseCount,
  parseName,
  parseDir,
  classify,
  MAX_NAME_LEN,
  MAX_DIR_LEN,
  MAX_SIZE,
  MAX_TOP,
  MAX_UNDO,
};
