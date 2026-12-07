const MAX_TOKEN = 16;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function validToken(text) {
  if (!text || text.length > MAX_TOKEN) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(text);
}

function parseIntStrict(text) {
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseBounded(text, low, high) {
  const value = parseIntStrict(text);
  if (value === null) {
    return { value: null, code: "ARG" };
  }
  if (value < low || value > high) {
    return { value: null, code: "RANGE" };
  }
  return { value, code: null };
}

function formatError(code) {
  return "ERR " + code;
}

module.exports = { tokenize, validToken, parseIntStrict, parseBounded, formatError };
