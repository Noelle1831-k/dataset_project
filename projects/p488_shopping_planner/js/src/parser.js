"use strict";

const MAX_TOKENS = 20;
const INT_CAP = 1000000000;

function splitWs(line) {
  const fields = [];
  let current = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current !== "") {
        fields.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    fields.push(current);
  }
  return fields;
}

function parseIntStrict(token, low, high) {
  if (token === undefined || token === null || token === "") {
    return { status: 1, value: 0 };
  }
  for (const ch of token) {
    if (ch < "0" || ch > "9") {
      return { status: 1, value: 0 };
    }
  }
  let value = 0;
  for (const ch of token) {
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_CAP) {
      return { status: 2, value: 0 };
    }
  }
  if (value < low || value > high) {
    return { status: 2, value: 0 };
  }
  return { status: 0, value };
}

function validWord(token, maxLen) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length === 0 || token.length > maxLen) {
    return false;
  }
  for (const ch of token) {
    const code = ch.charCodeAt(0);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (digit || upper || lower || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function requireInt(token, low, high) {
  const parsed = parseIntStrict(token, low, high);
  if (parsed.status === 1) {
    console.log("ERR ARG");
    return null;
  }
  if (parsed.status === 2) {
    console.log("ERR RANGE");
    return null;
  }
  return parsed.value;
}

function parseCapacity(token) {
  return requireInt(token, 1, 1000);
}

function parseZone(token) {
  return requireInt(token, 0, 999);
}

function parsePriority(token) {
  return requireInt(token, 0, 9);
}

module.exports = {
  MAX_TOKENS,
  splitWs,
  parseIntStrict,
  validWord,
  requireInt,
  parseCapacity,
  parseZone,
  parsePriority,
};
