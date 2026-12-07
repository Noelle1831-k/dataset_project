"use strict";

const SPORTS = ["basketball", "cycling", "running", "soccer", "tennis"];
const FIELDS = ["name", "sport", "skill", "avail"];
const SORTS = ["skill", "avail", "id"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !/^[0-9]+$/.test(raw) || raw.length > 9) {
    return undefined;
  }
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return undefined;
  }
  return value;
}

function parseAssignment(token) {
  const pieces = token.split("=");
  if (pieces.length !== 2 || pieces[1].length === 0) {
    return undefined;
  }
  if (!FIELDS.includes(pieces[0])) {
    return undefined;
  }
  return { field: pieces[0], value: pieces[1] };
}

function isName(raw) {
  return typeof raw === "string" && raw.length >= 1 && raw.length <= 16 &&
    /^[A-Za-z]+$/.test(raw);
}

function isSport(raw) {
  return SPORTS.includes(raw);
}

function parseLimit(raw) {
  return parseInteger(raw, 1, 50);
}

module.exports = {
  SPORTS,
  FIELDS,
  SORTS,
  tokenize,
  parseInteger,
  parseAssignment,
  isName,
  isSport,
  parseLimit
};
