"use strict";
class LexError extends Error {
  constructor(code, detail = "") { super(code); this.code = code; this.detail = detail; }
}
function tokenize(line) {
  const text = line.trim();
  if (!text) return null;
  const words = text.split(/\s+/);
  const args = {};
  for (let i = 1; i < words.length; i += 1) {
    const word = words[i];
    const at = word.indexOf("=");
    if (at < 0) throw new LexError("SYNTAX", word);
    const key = word.slice(0, at).toLowerCase();
    const value = word.slice(at + 1);
    if (!key || !value) throw new LexError("SYNTAX", word);
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("DUP_ARG", key);
    args[key] = value;
  }
  return { command: words[0].toUpperCase(), args };
}
function parseInteger(args, key, minimum = null, maximum = null, required = false, fallback = 0) {
  if (!(key in args)) {
    if (required) throw new LexError("MISSING_ARG", key);
    return fallback;
  }
  if (!/^[+-]?[0-9]+$/.test(args[key])) throw new LexError("BAD_INT", key);
  const value = parseInt(args[key], 10);
  if ((minimum !== null && value < minimum) || (maximum !== null && value > maximum)) throw new LexError("BAD_RANGE", key);
  return value;
}
function parseChoice(args, key, choices, fallback = null) {
  if (!(key in args)) {
    if (fallback === null) throw new LexError("MISSING_ARG", key);
    return fallback;
  }
  const value = args[key].toLowerCase();
  if (!choices.includes(value)) throw new LexError("BAD_CHOICE", key);
  return value;
}
function parseCsv(args, key) {
  return key in args ? args[key].split(",").filter((part) => part.length > 0) : [];
}
function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) if (!allowed.has(key)) throw new LexError("UNKNOWN_ARG", key);
}
module.exports = { LexError, tokenize, parseInteger, parseChoice, parseCsv, rejectUnknown };
