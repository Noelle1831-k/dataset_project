const MAX_TOKEN_INT = 1000000000000000;

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_TOKEN_INT) {
    return null;
  }
  return value;
}

function isIdentifier(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 32) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(text);
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function validStatus(text) {
  return text === "unexplored" || text === "cleared" || text === "failed";
}

module.exports = { tokenize, parseInteger, isIdentifier, inRange, validStatus };
