"use strict";

// Line tokenizer, typed numeric/token decoders and syntax validators.

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_BADARG = "ERR BADARG";
const ERR_NOTFOUND = "ERR NOTFOUND";
const ERR_EXISTS = "ERR EXISTS";
const ERR_EMPTY = "ERR EMPTY";
const ERR_RANGE = "ERR RANGE";
const MAX_TOKENS = 16;
const MAX_ROLLBACK = 1000000;

class LexError extends Error {
  constructor(code, detail) {
    super(code);
    this.name = "LexError";
    this.code = code;
    this.detail = detail || "";
  }
}

function isAsciiWord(token) {
  for (const ch of token) {
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "-" || ch === "_")) return false;
  }
  return true;
}

function isIntToken(token) {
  if (!token) return false;
  const body = token[0] === "+" || token[0] === "-" ? token.slice(1) : token;
  if (!body) return false;
  for (const ch of body) {
    if (ch < "0" || ch > "9") return false;
  }
  return true;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) return [];
  return trimmed.split(/[ \t]+/);
}

function decodeInt(token, lo, hi) {
  if (!isIntToken(token)) throw new LexError(ERR_BADARG, token);
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < lo || value > hi) {
    throw new LexError(ERR_BADARG, token);
  }
  return value;
}

function decodeWord(token, loLen, hiLen) {
  const length = token ? token.length : 0;
  if (length < loLen || length > hiLen || !isAsciiWord(token)) {
    throw new LexError(ERR_BADARG, token);
  }
  return token;
}

function decodePairs(tokens, allowed, minCount, maxCount) {
  if (tokens.length < minCount || tokens.length > maxCount) {
    throw new LexError(ERR_SYNTAX, "pairs");
  }
  const out = {};
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq <= 0 || token.indexOf("=", eq + 1) >= 0) throw new LexError(ERR_SYNTAX, token);
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (!allowed.includes(key) || value === "") throw new LexError(ERR_SYNTAX, token);
    if (Object.prototype.hasOwnProperty.call(out, key)) throw new LexError(ERR_SYNTAX, token);
    out[key] = value;
  }
  return out;
}

module.exports = {
  ERR_SYNTAX, ERR_BADARG, ERR_NOTFOUND, ERR_EXISTS, ERR_EMPTY, ERR_RANGE,
  MAX_TOKENS, MAX_ROLLBACK, LexError,
  isAsciiWord, isIntToken, tokenize, decodeInt, decodeWord, decodePairs,
};
