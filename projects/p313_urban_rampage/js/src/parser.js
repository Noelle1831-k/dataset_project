const INT_RE = /^[+-]?[0-9]+$/;

function tokenize(line) {
  const out = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (cur !== "") {
        out.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur !== "") {
    out.push(cur);
  }
  return out;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (!INT_RE.test(tok)) {
    return null;
  }
  const val = parseInt(tok, 10);
  if (!Number.isSafeInteger(val)) {
    return null;
  }
  return val;
}

function parseRange(tok, lo, hi) {
  const val = parseInteger(tok);
  if (val === null) {
    return null;
  }
  if (val < lo || val > hi) {
    return null;
  }
  return val;
}

function validName(tok) {
  if (typeof tok !== "string") {
    return false;
  }
  if (tok.length < 1 || tok.length > 24) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const isLower = ch >= "a" && ch <= "z";
    const isDigit = ch >= "0" && ch <= "9";
    if (!isLower && !isDigit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function clamp(value, lo, hi) {
  let out = value;
  if (out < lo) {
    out = lo;
  }
  if (out > hi) {
    out = hi;
  }
  return out;
}

module.exports = { tokenize, parseInteger, parseRange, validName, clamp };
