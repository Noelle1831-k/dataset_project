// Line tokenizer and typed decoders for the dungeon CLI.
const LIMITS = {
  minDepth: 1,
  maxDepth: 12,
  maxGold: 1000,
  maxPower: 1000,
  maxThreat: 100,
  maxReward: 100,
  idMaxLen: 16,
};
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;
const INT_PATTERN = /^[+-]?\d+$/;

function splitLine(line) {
  const parts = line.trim().split(/\s+/);
  return parts.filter((token) => token.length > 0);
}

function commandOf(tokens) {
  if (!tokens || tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function parseInteger(token) {
  if (token === undefined || token === null || token === "") {
    return undefined;
  }
  if (!INT_PATTERN.test(token)) {
    return undefined;
  }
  const value = Number(token);
  if (!Number.isFinite(value)) {
    return undefined;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === undefined || value === null) {
    return false;
  }
  return value >= low && value <= high;
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length < 1 || token.length > LIMITS.idMaxLen) {
    return false;
  }
  return ID_PATTERN.test(token);
}

function normalizeKind(token) {
  if (!token) {
    return "";
  }
  return token.toUpperCase();
}

module.exports = {
  LIMITS,
  splitLine,
  commandOf,
  parseInteger,
  inRange,
  validId,
  normalizeKind,
};
