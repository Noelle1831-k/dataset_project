"use strict";

const KINDS = ["idea", "map", "flow", "diagram"];
const FIELDS = ["page", "kind", "color", "label", "weight"];

function splitLine(line) {
  const text = line.trim();
  if (!text) {
    return { command: "", tokens: [] };
  }
  const tokens = text.split(/\s+/);
  return { command: tokens[0].toUpperCase(), tokens: tokens.slice(1) };
}

function parseStrict(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let body = text;
  if (body[0] === "+") {
    body = body.slice(1);
  } else if (body[0] === "-") {
    return null;
  }
  if (body.length === 0 || body.length > 6 || !/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = Number(body);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function isToken(text, limit = 24) {
  if (!text || text.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function validKind(text) {
  return KINDS.includes(text);
}

function argCount(tokens, expected) {
  return tokens.length === expected;
}

function validateIdea(page, kind, color, label, weight) {
  if (parseStrict(page, 1, 999) === null) {
    return false;
  }
  if (!validKind(kind) || !isToken(color) || !isToken(label)) {
    return false;
  }
  return parseStrict(weight, 1, 100) !== null;
}

function validateField(field, value) {
  if (field === "page") {
    return parseStrict(value, 1, 999) !== null;
  }
  if (field === "kind") {
    return validKind(value);
  }
  if (field === "color" || field === "label") {
    return isToken(value);
  }
  if (field === "weight") {
    return parseStrict(value, 1, 100) !== null;
  }
  return false;
}

module.exports = {
  KINDS, FIELDS, splitLine, parseStrict, isToken, validKind, argCount,
  validateIdea, validateField,
};
