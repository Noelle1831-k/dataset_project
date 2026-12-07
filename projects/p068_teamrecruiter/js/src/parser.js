const MAX_TOKEN = 63;
const MAX_INT = 1000000000;
const INT_PATTERN = /^-?\d+$/;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || !INT_PATTERN.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < -MAX_INT || value > MAX_INT) {
    return null;
  }
  return value;
}

function parseNonNeg(token) {
  const value = parseInteger(token);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function parsePositive(token) {
  const value = parseNonNeg(token);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function tokenOk(token) {
  return typeof token === "string" && token.length > 0 && token.length <= MAX_TOKEN;
}

function hasArity(parts, expected) {
  return parts.length === expected;
}

function failure(code) {
  return ["ERR " + code];
}

module.exports = {
  MAX_TOKEN,
  MAX_INT,
  tokenize,
  parseInteger,
  parseNonNeg,
  parsePositive,
  tokenOk,
  hasArity,
  failure,
};
