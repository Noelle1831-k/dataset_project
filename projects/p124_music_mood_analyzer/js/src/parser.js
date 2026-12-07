"use strict";

const MAX_ID_LEN = 24;
const TEMPO_MIN = 30;
const TEMPO_MAX = 300;
const FEATURE_MIN = 0;
const FEATURE_MAX = 100;

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let index = 0; index < line.length; index += 1) {
    const ch = line[index];
    if (ch === " " || ch === "\t") {
      if (current !== "") {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    tokens.push(current);
  }
  return tokens;
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  let total = 0;
  let digits = 0;
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index) - 48;
    if (code < 0 || code > 9) {
      return null;
    }
    total = total * 10 + code;
    digits += 1;
    if (digits > 12) {
      return null;
    }
  }
  return sign * total;
}

function validId(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > MAX_ID_LEN) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  const upper = text.toUpperCase();
  if (upper === "QUIT" || upper === "EOF") {
    return false;
  }
  return true;
}

function checkRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function validateTrackArgs(tokens) {
  if (tokens.length !== 6) {
    return { pair: null, error: "ARG_COUNT" };
  }
  const trackId = tokens[1];
  if (!validId(trackId)) {
    return { pair: null, error: "BAD_ID" };
  }
  const values = [];
  for (let index = 2; index < 6; index += 1) {
    const parsed = parseInteger(tokens[index]);
    if (parsed === null) {
      return { pair: null, error: "BAD_INT" };
    }
    values.push(parsed);
  }
  if (!checkRange(values[0], TEMPO_MIN, TEMPO_MAX)) {
    return { pair: null, error: "RANGE" };
  }
  for (let index = 1; index < 4; index += 1) {
    if (!checkRange(values[index], FEATURE_MIN, FEATURE_MAX)) {
      return { pair: null, error: "RANGE" };
    }
  }
  return { pair: { trackId, features: values }, error: null };
}

function parseCommand(tokens) {
  if (tokens === null || tokens === undefined || tokens.length === 0) {
    return { cmd: null, rest: null };
  }
  return { cmd: tokens[0].toUpperCase(), rest: tokens.slice(1) };
}

module.exports = {
  MAX_ID_LEN, TEMPO_MIN, TEMPO_MAX, FEATURE_MIN, FEATURE_MAX,
  tokenize, parseInteger, validId, checkRange, validateTrackArgs, parseCommand,
};
