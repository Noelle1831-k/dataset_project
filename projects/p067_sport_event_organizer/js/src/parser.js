const INT_RE = /^-?[0-9]+$/;
const WORD_RE = /^[A-Za-z0-9_-]+$/;
const TOKEN_RE = /[^ \t\r\n]+/g;

function parseLine(line) {
  if (!line) {
    return [];
  }
  const matches = line.match(TOKEN_RE);
  return matches === null ? [] : matches;
}

function parseInteger(text) {
  if (typeof text !== "string" || !INT_RE.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function validWord(text) {
  return typeof text === "string" && WORD_RE.test(text);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function errorLine(code) {
  return "ERR " + code;
}

module.exports = { parseLine, parseInteger, validWord, inRange, errorLine };
