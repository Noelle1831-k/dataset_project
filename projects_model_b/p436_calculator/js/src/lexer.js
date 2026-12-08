"use strict";

const MAX_TOKEN_LEN = 96;
const SAFE_LIMIT = 9007199254740991;

function tokenize(line) {
  const stripped = line.trim();
  if (!stripped) return null;
  const parts = stripped.split(/\s+/);
  if (parts.some((part) => part.length > MAX_TOKEN_LEN)) return [];
  return parts;
}

function isIntToken(token) {
  if (!token) return false;
  const body = token[0] === "-" ? token.slice(1) : token;
  if (!body || body.length > 19) return false;
  if (!/^[0-9]+$/.test(body)) return false;
  if (body.length > 1 && body[0] === "0") return false;
  return true;
}

function isAsciiLetter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isAsciiDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function parseInteger(token, limit) {
  if (!isIntToken(token)) return { ok: false, value: 0 };
  const negative = token[0] === "-";
  const body = negative ? token.slice(1) : token;
  const value = Number(body) * (negative ? -1 : 1);
  if (value > limit || value < -limit) return { ok: false, value: 0 };
  return { ok: true, value };
}

function parseUnsigned(token, limit) {
  if (!isIntToken(token) || token[0] === "-") return { ok: false, value: 0 };
  const value = Number(token);
  if (value > limit) return { ok: false, value: 0 };
  return { ok: true, value };
}

function validName(token) {
  if (!token || token.length > 24) return false;
  if (!isAsciiLetter(token[0]) && token[0] !== "_") return false;
  for (let index = 1; index < token.length; index += 1) {
    const ch = token[index];
    if (!isAsciiLetter(ch) && !isAsciiDigit(ch) && ch !== "_") return false;
  }
  return true;
}

function validKind(token) {
  return token === "RAW" || token === "SCI" || token === "CONV" || token === "PCT";
}

function splitPair(token, sep) {
  const marks = sep === undefined ? ":" : sep;
  const at = token.indexOf(marks);
  if (at <= 0 || at === token.length - 1) return null;
  if (token.indexOf(marks, at + 1) !== -1) return null;
  return [token.slice(0, at), token.slice(at + 1)];
}

module.exports = {
  MAX_TOKEN_LEN,
  SAFE_LIMIT,
  tokenize,
  isIntToken,
  parseInteger,
  parseUnsigned,
  validName,
  validKind,
  splitPair
};
