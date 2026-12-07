const MAX_ID_LEN = 12;
const MAX_COORD = 100;
const MAX_STEP = 5;
const VALID_KINDS = ["E", "O", "P"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseBounded(text, low, high) {
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(text) {
  if (!/^[A-Za-z0-9_]{1,12}$/.test(text)) {
    return null;
  }
  return text;
}

function parseKind(text) {
  if (VALID_KINDS.indexOf(text) < 0) {
    return null;
  }
  return text;
}

function parseCoord(text) {
  return parseBounded(text, -MAX_COORD, MAX_COORD);
}

function parseStep(text) {
  return parseBounded(text, -MAX_STEP, MAX_STEP);
}

module.exports = {
  MAX_ID_LEN,
  MAX_COORD,
  MAX_STEP,
  tokenize,
  parseBounded,
  parseId,
  parseKind,
  parseCoord,
  parseStep,
};
