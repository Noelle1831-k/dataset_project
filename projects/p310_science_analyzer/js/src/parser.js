const MIN_VALUE = -1000000;
const MAX_VALUE = 1000000;
const MAX_ID_LEN = 31;
const MAX_METRIC_LEN = 31;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(text, low = MIN_VALUE, high = MAX_VALUE) {
  if (!text) {
    return null;
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0 || !/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isIdentifier(text) {
  if (!text || text.length > MAX_ID_LEN) {
    return false;
  }
  return /^[A-Za-z][A-Za-z0-9_-]*$/.test(text);
}

function isMetric(text) {
  if (!text || text.length > MAX_METRIC_LEN) {
    return false;
  }
  return /^[A-Za-z][A-Za-z0-9_]*$/.test(text);
}

function normalizeMetric(text) {
  return text.toLowerCase();
}

function commandName(text) {
  return text.toUpperCase();
}

function arityOk(tokens, expected) {
  return tokens.length === expected;
}

module.exports = {
  tokenize,
  parseInteger,
  isIdentifier,
  isMetric,
  normalizeMetric,
  commandName,
  arityOk,
};
