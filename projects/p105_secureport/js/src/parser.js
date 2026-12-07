"use strict";

const PROTOS = ["TCP", "UDP"];
const ACTIONS = ["ALLOW", "BLOCK"];
const VERDICTS = ["OK", "DENY"];
const FIELDS = ["score", "action", "proto"];
const MAX_PORTS = 64;
const MAX_SCORE = 1000;
const MAX_BYTES = 1000000;
const PORT_MIN = 1;
const PORT_MAX = 65535;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlnum(ch) {
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  return ch >= "A" && ch <= "Z";
}

function parseInteger(text) {
  if (text === undefined || text === null) {
    return null;
  }
  let body = text;
  if (body.startsWith("+") || body.startsWith("-")) {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let index = 0; index < body.length; index += 1) {
    if (!isDigit(body[index])) {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isFinite(value)) {
    return null;
  }
  return value;
}

function validId(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 16) {
    return false;
  }
  if (!isAlnum(text[0])) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    if (!isAlnum(ch) && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validProto(text) {
  return PROTOS.indexOf(text) >= 0;
}

function validAction(text) {
  return ACTIONS.indexOf(text) >= 0;
}

function validVerdict(text) {
  return VERDICTS.indexOf(text) >= 0;
}

function inBounds(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function portInRange(value) {
  return inBounds(value, PORT_MIN, PORT_MAX);
}

function scoreInRange(value) {
  return inBounds(value, 0, MAX_SCORE);
}

function bytesInRange(value) {
  return inBounds(value, 0, MAX_BYTES);
}

module.exports = {
  PROTOS, ACTIONS, VERDICTS, FIELDS, MAX_PORTS, MAX_SCORE, MAX_BYTES,
  PORT_MIN, PORT_MAX, tokenize, parseInteger, validId, validProto,
  validAction, validVerdict, inBounds, portInRange, scoreInRange, bytesInRange,
};
