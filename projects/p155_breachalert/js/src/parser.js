"use strict";

const VALID_STATES = ["OPEN", "TRIAGED", "CLOSED"];
const MAX_ID = 1000000;
const MAX_RISK = 10000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseSignedInt(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let start = 0;
  if (text[0] === "-") {
    start = 1;
  }
  if (start >= text.length || text.length - start > 15) {
    return null;
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
  }
  return start === 1 ? -value : value;
}

function parseId(text) {
  const value = parseSignedInt(text);
  if (value === null) {
    return { value: null, err: "ERR ARG" };
  }
  if (value < 1 || value > MAX_ID) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value, err: null };
}

function parseSev(text) {
  const value = parseSignedInt(text);
  if (value === null) {
    return { value: null, err: "ERR ARG" };
  }
  if (value < 1 || value > 5) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value, err: null };
}

function parseRisk(text) {
  const value = parseSignedInt(text);
  if (value === null) {
    return { value: null, err: "ERR ARG" };
  }
  if (value < 0 || value > MAX_RISK) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value, err: null };
}

function parseState(text) {
  if (VALID_STATES.indexOf(text) >= 0) {
    return { value: text, err: null };
  }
  return { value: null, err: "ERR ARG" };
}

function parseAsset(text) {
  if (text === undefined || text === null || text.length < 1 || text.length > 32) {
    return { value: null, err: "ERR ARG" };
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (!digit && !lower && !upper && ch !== "_" && ch !== "-") {
      return { value: null, err: "ERR ARG" };
    }
  }
  return { value: text, err: null };
}

function parseFilterState(text) {
  if (text === "*" || text === "ANY") {
    return { value: "*", err: null };
  }
  return parseState(text);
}

module.exports = {
  VALID_STATES,
  MAX_ID,
  MAX_RISK,
  tokenize,
  parseSignedInt,
  parseId,
  parseSev,
  parseRisk,
  parseState,
  parseAsset,
  parseFilterState,
};
