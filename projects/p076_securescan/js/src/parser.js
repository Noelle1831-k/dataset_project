const MIN_ID = 1;
const MAX_ID = 99999;
const MAX_HASH = 1000000000;
const MAX_RISK = 100;

function parseInteger(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-" || text[0] === "+") {
    if (text[0] === "-") {
      sign = -1;
    }
    index = 1;
  }
  if (index >= text.length) {
    return null;
  }
  let value = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 1000000000000) {
      return null;
    }
    index += 1;
  }
  value *= sign;
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function splitLine(line) {
  const clean = line.trim();
  if (clean.length === 0) {
    return [];
  }
  return clean.split(/[ \t\r\n\f\v]+/);
}

function validName(token) {
  return /^[A-Za-z0-9._-]{1,24}$/.test(token);
}

function validKind(token) {
  return token === "FILE" || token === "APP";
}

function validCode(token) {
  return /^[A-Z0-9_]{1,16}$/.test(token);
}

module.exports = {
  MIN_ID,
  MAX_ID,
  MAX_HASH,
  MAX_RISK,
  parseInteger,
  splitLine,
  validName,
  validKind,
  validCode,
};
