const ID_RE = /^[A-Za-z][A-Za-z0-9_-]{0,23}$/;
const NUM_RE = /^[0-9]+$/;

function splitLine(line) {
  const clean = line.trim();
  if (clean.length === 0) {
    return [null, []];
  }
  const parts = clean.split(/\s+/);
  return [parts[0].toUpperCase(), parts.slice(1)];
}

function parseUInt(text, low, high) {
  if (!NUM_RE.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseDay(text) {
  return parseUInt(text, 1, 31);
}

function parseAmount(text) {
  return parseUInt(text, 0, 999999999);
}

function parseKind(text) {
  const upper = text.toUpperCase();
  if (upper === "INCOME" || upper === "EXPENSE") {
    return upper;
  }
  return null;
}

function validToken(text) {
  return ID_RE.test(text);
}

function validId(text) {
  return validToken(text);
}

function validCategory(text) {
  return validToken(text);
}

module.exports = {
  splitLine,
  parseUInt,
  parseDay,
  parseAmount,
  parseKind,
  validId,
  validCategory,
};
