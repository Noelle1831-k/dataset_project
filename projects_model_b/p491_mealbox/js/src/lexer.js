const { DomainError, PLANS } = require("./domain");

const CODE_RE = /^[A-Z0-9]{1,10}$/;
const INT_RE = /^-?[0-9]+$/;

function tokenize(line) {
  if (line.length > 256) {
    throw new DomainError("SYNTAX");
  }
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function expect(tokens, count) {
  if (tokens.length !== count) {
    throw new DomainError("ARG");
  }
}

function parseCode(raw) {
  if (!CODE_RE.test(raw)) {
    throw new DomainError("SYNTAX");
  }
  return raw;
}

function parseIntStrict(raw) {
  if (!INT_RE.test(raw)) {
    throw new DomainError("SYNTAX");
  }
  return Number.parseInt(raw, 10);
}

function parseBoundedInt(raw, low, high) {
  const value = parseIntStrict(raw);
  if (value < low || value > high) {
    throw new DomainError("RANGE");
  }
  return value;
}

function parsePlan(raw) {
  if (!PLANS.includes(raw)) {
    throw new DomainError("PLAN");
  }
  return raw;
}

function parseQty(raw) {
  return parseBoundedInt(raw, 1, 9);
}

module.exports = { tokenize, expect, parseCode, parseBoundedInt, parsePlan, parseQty };
