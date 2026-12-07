const MAX_TOKEN = 32;
const INT_CAP = 1000000000000;

function splitFields(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function upper(token) {
  let out = "";
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch >= "a" && ch <= "z") {
      out += String.fromCharCode(ch.charCodeAt(0) - 32);
    } else {
      out += ch;
    }
  }
  return out;
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function parseStrictInt(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let idx = 0;
  let sign = 1;
  if (tok[0] === "-" || tok[0] === "+") {
    if (tok[0] === "-") {
      sign = -1;
    }
    idx = 1;
  }
  if (idx >= tok.length) {
    return null;
  }
  let value = 0;
  while (idx < tok.length) {
    const ch = tok[idx];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_CAP) {
      return null;
    }
    idx += 1;
  }
  return sign * value;
}

function validToken(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > MAX_TOKEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (isAlpha(ch) || isDigit(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function err(code) {
  return "ERR " + code;
}

function toInt(tok) {
  const value = parseStrictInt(tok);
  if (value === null) {
    return { value: 0, bad: err("ARG") };
  }
  return { value: value, bad: null };
}

module.exports = {
  MAX_TOKEN,
  splitFields,
  upper,
  parseStrictInt,
  validToken,
  inRange,
  err,
  toInt,
};
