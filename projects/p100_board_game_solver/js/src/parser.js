"use strict";

const MAX_CELL = 9;
const MAX_BOARD = 100;
const MAX_STEPS = 3;
const MAX_RESOURCE = 1000000;
const INT_LIMIT = 2147483647;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigitCode(code) {
  return code >= 48 && code <= 57;
}

function isLetterCode(code) {
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function isIdentifier(token) {
  if (!token || token.length > 16) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const ok = isLetterCode(code) || isDigitCode(code) || token[index] === "_" || token[index] === "-";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function parseInteger(token) {
  if (!token || token.length === 0) {
    return { ok: false, value: 0 };
  }
  let index = 0;
  let sign = 1;
  if (token[0] === "-") {
    sign = -1;
    index = 1;
  } else if (token[0] === "+") {
    index = 1;
  }
  if (index >= token.length) {
    return { ok: false, value: 0 };
  }
  let value = 0;
  while (index < token.length) {
    const code = token.charCodeAt(index);
    if (!isDigitCode(code)) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (code - 48);
    if (value > INT_LIMIT) {
      return { ok: false, value: 0 };
    }
    index += 1;
  }
  return { ok: true, value: sign * value };
}

function parsePositive(token, low, high) {
  const parsed = parseInteger(token);
  if (!parsed.ok) {
    return { ok: false, value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: parsed.value };
}

function expectArity(tokens, count) {
  return tokens.length === count;
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

module.exports = {
  MAX_CELL,
  MAX_BOARD,
  MAX_STEPS,
  MAX_RESOURCE,
  tokenize,
  isIdentifier,
  parseInteger,
  parsePositive,
  expectArity,
  commandOf,
};
