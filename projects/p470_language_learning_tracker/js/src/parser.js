const INT_RE = /^[+-]?\d+$/;
const TERM_RE = /^[A-Za-z0-9_-]+$/;
const MAX_INT = 1000000000;

function splitArgs(line) {
  return line.trim().split(/\s+/);
}

function parseIntStrict(text) {
  if (!INT_RE.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_INT) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function validTerm(text) {
  return TERM_RE.test(text) && text.length <= 32;
}

function requireArgc(args, count) {
  return args.length === count;
}

module.exports = { splitArgs, parseIntStrict, inRange, validTerm, requireArgc };
