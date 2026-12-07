const INT_RE = /^-?[0-9]+$/;
const MAX_IDENT = 32;
const MAX_EVENTS = 2048;
const MAX_RULES = 512;
const MAX_ALERTS = 8192;
const MAX_HISTORY = 4096;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function parseIntStrict(token, low, high) {
  if (typeof token !== "string" || !INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseAction(token) {
  if (token === "allow" || token === "deny") {
    return token;
  }
  return null;
}

function parseIdent(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > MAX_IDENT) {
    return null;
  }
  return token;
}

function parseSeverity(token) {
  return parseIntStrict(token, 1, 5);
}

function parsePort(token) {
  return parseIntStrict(token, 0, 65535);
}

function parseBytes(token) {
  return parseIntStrict(token, 1, 1000000000);
}

function parseThreshold(token) {
  return parseIntStrict(token, 1, 1000000000);
}

function parseRange(token) {
  return parseIntStrict(token, 0, 1000000000);
}

function validEventAction(token) {
  return parseAction(token) !== null;
}

module.exports = {
  MAX_IDENT,
  MAX_EVENTS,
  MAX_RULES,
  MAX_ALERTS,
  MAX_HISTORY,
  tokenize,
  parseIntStrict,
  parseAction,
  parseIdent,
  parseSeverity,
  parsePort,
  parseBytes,
  parseThreshold,
  parseRange,
  validEventAction,
};
