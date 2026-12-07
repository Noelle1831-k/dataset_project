const MAX_NAME = 24;
const MAX_CAP = 5000;
const MAX_VALUE = 1000000;
const MIN_VALUE = -1000000;

function splitWs(line) {
  return line.split(/\s+/).filter((token) => token.length > 0);
}

function parseIntToken(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  const start = tok[0] === "+" || tok[0] === "-" ? 1 : 0;
  if (start >= tok.length || tok.length - start > 9) {
    return null;
  }
  let value = 0;
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  if (start === 1 && tok[0] === "-") {
    value = -value;
  }
  return value;
}

function validName(name) {
  if (name === undefined || name.length === 0 || name.length > MAX_NAME) {
    return false;
  }
  const first = name[0];
  const firstOk = (first >= "a" && first <= "z") || (first >= "A" && first <= "Z");
  if (!firstOk) {
    return false;
  }
  for (let i = 1; i < name.length; i += 1) {
    const ch = name[i];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const other = (ch >= "0" && ch <= "9") || ch === "_";
    if (!letter && !other) {
      return false;
    }
  }
  return true;
}

function parseCap(tok) {
  const value = parseIntToken(tok);
  if (value === null || value < 1 || value > MAX_CAP) {
    return null;
  }
  return value;
}

function parseValue(tok) {
  const value = parseIntToken(tok);
  if (value === null || value < MIN_VALUE || value > MAX_VALUE) {
    return null;
  }
  return value;
}

function parsePositive(tok) {
  const value = parseIntToken(tok);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

module.exports = {
  MAX_NAME,
  MAX_CAP,
  MAX_VALUE,
  MIN_VALUE,
  splitWs,
  parseIntToken,
  validName,
  parseCap,
  parseValue,
  parsePositive,
};
