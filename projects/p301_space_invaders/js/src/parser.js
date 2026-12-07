// Line tokenizer plus integer and argument validation helpers.

const ALPHA = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_";

function tokenize(line) {
  let tokens = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (cur.length > 0) {
        tokens.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur.length > 0) {
    tokens.push(cur);
  }
  return tokens;
}

function isInt(tok) {
  if (tok === undefined || tok.length === 0) {
    return false;
  }
  let body = tok;
  if (tok[0] === "+" || tok[0] === "-") {
    body = tok.slice(1);
  }
  if (body.length === 0 || body.length > 9) {
    return false;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseIntTok(tok) {
  const sign = tok[0] === "-" ? -1 : 1;
  let body = tok;
  if (tok[0] === "-" || tok[0] === "+") {
    body = tok.slice(1);
  }
  return sign * parseInt(body, 10);
}

function parseIntArg(tokens, idx, lo, hi) {
  if (idx >= tokens.length) {
    return { value: 0, ok: false };
  }
  const tok = tokens[idx];
  if (!isInt(tok)) {
    return { value: 0, ok: false };
  }
  const value = parseIntTok(tok);
  if (value < lo || value > hi) {
    return { value: 0, ok: false };
  }
  return { value, ok: true };
}

function validId(tok) {
  if (tok === undefined || tok.length === 0 || tok.length > 24) {
    return false;
  }
  for (const ch of tok) {
    if (!ALPHA.includes(ch)) {
      return false;
    }
  }
  return true;
}

function validKind(tok) {
  if (tok === "player" || tok === "alien") {
    return true;
  }
  if (tok === "boss") {
    return true;
  }
  return tok === "powerup";
}

module.exports = {
  ALPHA,
  tokenize,
  isInt,
  parseIntTok,
  parseIntArg,
  validId,
  validKind,
};
