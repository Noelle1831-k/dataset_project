// Line tokenizer plus strict integer and identifier validation helpers.

const MAX_ID_LEN = 32;
const MAX_NAME_LEN = 96;
const MAX_ABS_INT = 1000000;

function tokenize(line) {
  return line.split(/\s+/).filter((tok) => tok.length > 0);
}

function headAndRest(line) {
  const text = String(line).trim();
  if (text.length === 0) {
    return { cmd: "", rest: "" };
  }
  let idx = 0;
  while (idx < text.length && !/\s/.test(text[idx])) {
    idx += 1;
  }
  return { cmd: text.slice(0, idx), rest: text.slice(idx).trim() };
}

function splitFields(rest, count) {
  const fields = [];
  let pos = 0;
  while (fields.length < count && pos < rest.length) {
    while (pos < rest.length && /\s/.test(rest[pos])) {
      pos += 1;
    }
    const start = pos;
    while (pos < rest.length && !/\s/.test(rest[pos])) {
      pos += 1;
    }
    if (start === pos) {
      break;
    }
    fields.push(rest.slice(start, pos));
  }
  return { fields, tail: rest.slice(pos).trim() };
}

function parseIntStrict(tok) {
  if (!tok) {
    return null;
  }
  let body = tok;
  let neg = false;
  if (body[0] === "-") {
    neg = true;
    body = body.slice(1);
  } else if (body[0] === "+") {
    return null;
  }
  if (body.length === 0 || body.length > 14) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(body);
  if (!Number.isFinite(value) || value > MAX_ABS_INT) {
    return null;
  }
  return neg ? -value : value;
}

function parseNonNegative(tok) {
  const val = parseIntStrict(tok);
  if (val === null || val < 0) {
    return null;
  }
  return val;
}

function validId(tok) {
  if (!tok || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const isDigit = ch >= "0" && ch <= "9";
    const isUpper = ch >= "A" && ch <= "Z";
    const isLower = ch >= "a" && ch <= "z";
    if (isDigit || isUpper || isLower || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validRegion(tok) {
  return validId(tok);
}

function validName(text) {
  if (!text || text.length > MAX_NAME_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 32 || code === 127) {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_ID_LEN,
  MAX_NAME_LEN,
  MAX_ABS_INT,
  tokenize,
  headAndRest,
  splitFields,
  parseIntStrict,
  parseNonNegative,
  validId,
  validRegion,
  validName,
};
