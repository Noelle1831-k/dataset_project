"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isInt(text) {
  if (text === undefined || text === null || text === "") {
    return false;
  }
  let body = String(text);
  if (body[0] === "-") {
    body = body.slice(1);
  }
  if (body === "") {
    return false;
  }
  for (let i = 0; i < body.length; i++) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function toInt(text) {
  if (!isInt(text)) {
    return null;
  }
  return Number(text);
}

function parseRange(text, low, high) {
  const val = toInt(text);
  if (val === null) {
    return null;
  }
  if (val < low || val > high) {
    return null;
  }
  return val;
}

function parsePositive(text) {
  const val = toInt(text);
  if (val === null || val <= 0) {
    return null;
  }
  return val;
}

function parseFlag(text) {
  const val = toInt(text);
  if (val === null) {
    return null;
  }
  if (val !== 0 && val !== 1) {
    return null;
  }
  return val;
}

function validName(text) {
  if (text === undefined || text === null || text === "") {
    return false;
  }
  for (let i = 0; i < text.length; i++) {
    if (/\s/.test(text[i])) {
      return false;
    }
  }
  return true;
}

function splitCmd(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { cmd: null, args: [] };
  }
  return { cmd: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = {
  tokenize,
  isInt,
  toInt,
  parseRange,
  parsePositive,
  parseFlag,
  validName,
  splitCmd,
};
