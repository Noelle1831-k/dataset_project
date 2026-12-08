// Primitive decoders and bounds checks for the converter protocol.
const INT_MIN = -1000000000;
const INT_MAX = 1000000000;
const FORMATS = ["csv", "json", "xml"];
const TYPES = ["int", "str", "bool"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function splitList(text) {
  return text.split(",");
}

function parseIntToken(text, lo = INT_MIN, hi = INT_MAX) {
  if (text === undefined || text === null || text.length === 0) return null;
  const negative = text[0] === "-";
  const body = negative ? text.slice(1) : text;
  if (body.length === 0) return null;
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) return null;
    value = value * 10 + (code - 48);
    if (value > hi) return null;
  }
  if (negative) value = -value;
  return value >= lo && value <= hi ? value : null;
}

function parseIdent(text, maxLen = 16) {
  if (!text || text.length > maxLen) return null;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const alnum = /[A-Za-z0-9]/.test(ch);
    if (!alnum && ch !== "_" && ch !== "-") return null;
  }
  return text;
}

function parseName(text, maxLen = 16) {
  if (!text || text.length > maxLen) return null;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!/[A-Za-z0-9_]/.test(ch)) return null;
  }
  return text;
}

function parseFormat(text) {
  const value = String(text).toLowerCase();
  return FORMATS.includes(value) ? value : null;
}

function parseType(text) {
  const value = String(text).toLowerCase();
  return TYPES.includes(value) ? value : null;
}

function validString(text) {
  if (!text || text.length > 32) return false;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (!/[A-Za-z0-9]/.test(ch) && "_.:/-".includes(ch) === false) return false;
  }
  return true;
}

function parseBool(text) {
  const value = String(text).toLowerCase();
  if (["true", "1", "yes"].includes(value)) return "true";
  if (["false", "0", "no"].includes(value)) return "false";
  return null;
}

function truncDiv(total, count) {
  if (count <= 0) return 0;
  return Math.trunc(total / count);
}

module.exports = {
  INT_MIN, INT_MAX, FORMATS, TYPES, tokenize, splitList, parseIntToken,
  parseIdent, parseName, parseFormat, parseType, validString, parseBool, truncDiv,
};
