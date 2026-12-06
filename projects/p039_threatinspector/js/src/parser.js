"use strict";

const CLASS_NAMES = ["clean", "pup", "suspicious", "malware", "ransomware"];
const CLASS_WEIGHT = {
  clean: 10,
  pup: 30,
  suspicious: 45,
  malware: 80,
  ransomware: 95
};
const MAX_ID = 24;
const MAX_NAME = 40;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseIntStrict(token, low, high) {
  if (token === undefined || token === null) {
    return null;
  }
  const text = token.trim();
  if (text.length === 0) {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (text[0] === "+") {
    start = 1;
  } else if (text[0] === "-") {
    sign = -1;
    start = 1;
  }
  if (start >= text.length) {
    return null;
  }
  let value = 0;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 1000000000000000) {
      return null;
    }
  }
  const signed = sign * value;
  if (signed < low || signed > high) {
    return null;
  }
  return signed;
}

function parseId(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token.length > MAX_ID) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if ((ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")) {
      continue;
    }
    if ((ch >= "0" && ch <= "9") || "_.:-".includes(ch)) {
      continue;
    }
    return null;
  }
  return token;
}

function parseName(token) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token.length > MAX_NAME) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 33 || code > 126) {
      return null;
    }
  }
  return token;
}

function parseClass(token) {
  if (token !== undefined && Object.prototype.hasOwnProperty.call(CLASS_WEIGHT, token)) {
    return token;
  }
  return null;
}

function parseFlags(token) {
  return parseIntStrict(token, 0, 15);
}

function validateArity(tokens, expected) {
  return tokens.length === expected;
}

function errorLine(code) {
  return ["ERR " + code];
}

module.exports = {
  CLASS_NAMES,
  CLASS_WEIGHT,
  tokenize,
  parseIntStrict,
  parseId,
  parseName,
  parseClass,
  parseFlags,
  validateArity,
  errorLine
};
