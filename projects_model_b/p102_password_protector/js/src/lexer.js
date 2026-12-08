"use strict";

function makeError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function isIntText(text) {
  if (!text) return false;
  const body = text[0] === "-" ? text.slice(1) : text;
  if (!body) return false;
  for (const ch of body) {
    if (ch < "0" || ch > "9") return false;
  }
  return true;
}

function parseInteger(text, low, high) {
  if (!isIntText(text)) throw makeError("TYPE");
  const value = Number(text);
  if (!Number.isFinite(value) || value < low || value > high) {
    throw makeError("RANGE");
  }
  return value;
}

function validKey(key) {
  if (!key || key[0] < "a" || key[0] > "z") return false;
  for (const ch of key) {
    const letter = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!letter && !digit && ch !== "_") return false;
  }
  return true;
}

function tokenize(line) {
  const fields = line.trim().split(/\s+/);
  if (!fields.length || !fields[0]) throw makeError("SYNTAX");
  const command = fields[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) throw makeError("SYNTAX");
  const tokens = {};
  for (let index = 1; index < fields.length; index += 1) {
    const field = fields[index];
    const splitAt = field.indexOf("=");
    if (splitAt < 0 || splitAt !== field.lastIndexOf("=")) {
      throw makeError("SYNTAX");
    }
    const key = field.slice(0, splitAt);
    const value = field.slice(splitAt + 1);
    if (!validKey(key) || !value) throw makeError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(tokens, key)) throw makeError("ARG");
    tokens[key] = value;
  }
  return { command, tokens };
}

function requireKeys(tokens, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(tokens)) {
    if (!allowed.has(key)) throw makeError("ARG");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(tokens, key)) throw makeError("ARG");
  }
  return tokens;
}

function intField(tokens, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(tokens, key)) throw makeError("ARG");
  return parseInteger(tokens[key], low, high);
}

module.exports = {
  makeError,
  isIntText,
  parseInteger,
  validKey,
  tokenize,
  requireKeys,
  intField,
};
