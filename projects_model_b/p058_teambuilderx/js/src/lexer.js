"use strict";

const SPORTS = ["basketball", "football", "baseball", "hockey"];
const ROLES = [
  "guard", "forward", "center", "pitcher", "catcher", "goalie",
  "defender", "striker", "winger", "quarterback",
];

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    throw new InputError("BAD_TYPE");
  }
  const signed = text[0] === "+" || text[0] === "-";
  const body = signed ? text.slice(1) : text;
  if (body.length === 0 || !/^[0-9]+$/.test(body)) {
    throw new InputError("BAD_TYPE");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new InputError("RANGE");
  }
  return value;
}

function parseWord(text, low, high) {
  if (typeof text !== "string" || !/^[A-Za-z0-9]+$/.test(text)) {
    throw new InputError("BAD_TYPE");
  }
  if (text.length < low || text.length > high) {
    throw new InputError("RANGE");
  }
  return text;
}

function requireSport(text) {
  if (!SPORTS.includes(text)) throw new InputError("UNKNOWN");
  return text;
}

function requireRole(text) {
  if (!ROLES.includes(text)) throw new InputError("UNKNOWN");
  return text;
}

module.exports = {
  SPORTS, ROLES, InputError, tokenize, parseInteger,
  parseWord, requireSport, requireRole,
};
