// Tokenizing and integer parsing helpers for the layout engine.

const MAXINT = Math.pow(2, 40);

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  const pieces = stripped.split(" ");
  const out = [];
  for (let i = 0; i < pieces.length; i += 1) {
    if (pieces[i] !== "") {
      out.push(pieces[i]);
    }
  }
  return out;
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i) - 48;
    if (code < 0 || code > 9) {
      return null;
    }
    value = value * 10 + code;
    if (value > MAXINT) {
      return null;
    }
  }
  return sign * value;
}

function parseArgs(tokens, lo, hi) {
  const out = [];
  let idx = lo;
  while (idx < hi) {
    const val = parseInteger(tokens[idx]);
    if (val === null) {
      return null;
    }
    out.push(val);
    idx += 1;
  }
  return out;
}

function inRange(value, lo, hi) {
  return value >= lo && value <= hi;
}

function parseId(tok) {
  if (tok === undefined || tok === null) {
    return null;
  }
  if (tok.length < 1 || tok.length > 24) {
    return null;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_")) {
      return null;
    }
  }
  return tok;
}

function validateBox(x, y, w, h, cw, ch) {
  if (w < 1 || h < 1) {
    return "RANGE";
  }
  if (x < 0 || y < 0) {
    return "BOUNDS";
  }
  if (x + w > cw || y + h > ch) {
    return "BOUNDS";
  }
  return "OK";
}

module.exports = { MAXINT, tokenize, parseInteger, parseArgs, inRange, parseId, validateBox };
