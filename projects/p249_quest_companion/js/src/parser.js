// Strict tokenizing and integer conversion for the line protocol.
const MAX_ID = 999999;
const MAX_TITLE = 64;
const MAX_CATEGORY = 32;
const MAX_DESC = 80;

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function parseNumber(token, low, high) {
  if (token === undefined || token.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validText(token, limit) {
  if (token === undefined || token.length === 0 || token.length > limit) {
    return false;
  }
  let index = 0;
  while (index < token.length) {
    const code = token.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
    index += 1;
  }
  return true;
}

function commandOf(tokens) {
  return tokens.length === 0 ? "" : tokens[0];
}

function countIs(tokens, expected) {
  return tokens.length === expected;
}

function errorLine(code) {
  return "ERR " + code;
}

module.exports = {
  MAX_ID,
  MAX_TITLE,
  MAX_CATEGORY,
  MAX_DESC,
  tokenize,
  parseNumber,
  validText,
  commandOf,
  countIs,
  errorLine,
};
