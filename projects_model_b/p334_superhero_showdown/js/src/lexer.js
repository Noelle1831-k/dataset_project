"use strict";

const ID_MAX_LEN = 24;
const INT_DIGITS_MAX = 12;

function asciiAlnum(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
}

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((tok) => tok.length > 0);
}

function validId(text) {
  if (!text || text.length > ID_MAX_LEN) return false;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!(asciiAlnum(ch) || ch === "_" || ch === "-")) return false;
  }
  return true;
}

function decodeKv(tokens) {
  const fields = {};
  for (let i = 0; i < tokens.length; i += 1) {
    const tok = tokens[i];
    const pos = tok.indexOf("=");
    if (pos <= 0 || pos === tok.length - 1) return { ok: false, err: "SYNTAX" };
    const key = tok.slice(0, pos);
    const value = tok.slice(pos + 1);
    if (!validId(key)) return { ok: false, err: "SYNTAX" };
    if (Object.prototype.hasOwnProperty.call(fields, key)) return { ok: false, err: "SYNTAX" };
    fields[key] = value;
  }
  return { ok: true, fields };
}

function decodeInt(text) {
  if (!text) return null;
  let body = text;
  if (text[0] === "-") body = text.slice(1);
  if (!body || body.length > INT_DIGITS_MAX) return null;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") return null;
  }
  const value = parseInt(text, 10);
  return Number.isSafeInteger(value) ? value : null;
}

function decodeRange(text, low, high) {
  const value = decodeInt(text);
  if (value === null) return { ok: false, err: "TYPE" };
  if (value < low || value > high) return { ok: false, err: "RANGE" };
  return { ok: true, value: value };
}

function requireField(fields, key) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) return { ok: false, err: "ARG" };
  return { ok: true, value: fields[key] };
}

function rejectUnknown(fields, allowed) {
  const keys = Object.keys(fields);
  for (let i = 0; i < keys.length; i += 1) {
    if (allowed.indexOf(keys[i]) < 0) return "SYNTAX";
  }
  return null;
}

module.exports = {
  ID_MAX_LEN: ID_MAX_LEN,
  INT_DIGITS_MAX: INT_DIGITS_MAX,
  asciiAlnum: asciiAlnum,
  splitTokens: splitTokens,
  validId: validId,
  decodeKv: decodeKv,
  decodeInt: decodeInt,
  decodeRange: decodeRange,
  requireField: requireField,
  rejectUnknown: rejectUnknown,
};
