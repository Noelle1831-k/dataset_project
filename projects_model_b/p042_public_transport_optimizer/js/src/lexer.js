"use strict";
class CliError extends Error {
  constructor(code) { super(code); this.code = code; }
}
const INT_RE = /^-?[0-9]+$/;
const ID_RE = /^[A-Za-z0-9]+$/;
const MODE_RE = /^[A-Z]+$/;
function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}
function decodeFields(tokens, allowed, required) {
  const fields = {};
  for (let i = 0; i < tokens.length; i += 1) {
    const token = tokens[i];
    const at = token.indexOf("=");
    if (at < 1) throw new CliError("ERR_SYNTAX");
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (allowed.indexOf(key) < 0 || Object.prototype.hasOwnProperty.call(fields, key) || value === "") {
      throw new CliError("ERR_ARG");
    }
    fields[key] = value;
  }
  for (let i = 0; i < required.length; i += 1) {
    if (!Object.prototype.hasOwnProperty.call(fields, required[i])) throw new CliError("ERR_ARG");
  }
  return fields;
}
function parseIntValue(text, low, high) {
  if (typeof text !== "string" || !INT_RE.test(text)) throw new CliError("ERR_TYPE");
  const value = Number(text);
  if (!Number.isSafeInteger(value)) throw new CliError("ERR_TYPE");
  if (value < low || value > high) throw new CliError("ERR_RANGE");
  return value;
}
function parseMode(text) {
  const token = text.toUpperCase();
  if (!MODE_RE.test(token)) throw new CliError("ERR_ARG");
  return token;
}
function parseId(text) {
  if (text.length < 1 || text.length > 12 || !ID_RE.test(text)) throw new CliError("ERR_ARG");
  return text;
}
module.exports = { CliError, tokenize, decodeFields, parseIntValue, parseMode, parseId };
