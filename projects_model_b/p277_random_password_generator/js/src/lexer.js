"use strict";

function makeError(code, message) {
  const error = new Error(message);
  error.code = code;
  return error;
}

function isAsciiAlpha(ch) {
  return (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
}

function isAsciiDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isKey(text) {
  if (text.length === 0) return false;
  for (const ch of text) {
    if (!(isAsciiAlpha(ch) || isAsciiDigit(ch) || ch === "_")) return false;
  }
  return true;
}

function tokenize(line) {
  const words = line.trim().split(/[ \t]+/);
  if (words.length === 0 || words[0] === "") {
    throw makeError("E_SYNTAX", "empty command");
  }
  const verb = words[0].toUpperCase();
  if (!isAsciiAlpha(verb[0])) throw makeError("E_SYNTAX", "bad command token");
  for (let i = 1; i < verb.length; i += 1) {
    if (!isAsciiAlpha(verb[i])) throw makeError("E_SYNTAX", "bad command token");
  }
  const values = {};
  for (let i = 1; i < words.length; i += 1) {
    const word = words[i];
    const equals = word.indexOf("=");
    if (equals < 0 || equals !== word.lastIndexOf("=")) {
      throw makeError("E_SYNTAX", "expected key=value");
    }
    const key = word.slice(0, equals).toLowerCase();
    const raw = word.slice(equals + 1);
    if (!isKey(key) || raw === "") {
      throw makeError("E_SYNTAX", "bad key or value");
    }
    if (Object.prototype.hasOwnProperty.call(values, key)) {
      throw makeError("E_ARG", "duplicate key " + key);
    }
    values[key] = raw;
  }
  return { verb, values };
}

function parseInteger(values, key, low, high, defaultValue, required) {
  if (!Object.prototype.hasOwnProperty.call(values, key)) {
    if (required) throw makeError("E_ARG", "missing " + key);
    return defaultValue;
  }
  const raw = values[key];
  if (raw.length === 0) throw makeError("E_ARG", key + " must be an integer");
  for (const ch of raw) {
    if (!isAsciiDigit(ch)) throw makeError("E_ARG", key + " must be an integer");
  }
  if (raw.length > 1 && raw[0] === "0") {
    throw makeError("E_ARG", key + " has a leading zero");
  }
  const number = Number.parseInt(raw, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw makeError("E_RANGE", key + " out of range");
  }
  return number;
}

function parseBool(values, key, required, defaultValue) {
  if (!Object.prototype.hasOwnProperty.call(values, key)) {
    if (required) throw makeError("E_ARG", "missing " + key);
    return defaultValue;
  }
  if (values[key] === "0") return 0;
  if (values[key] === "1") return 1;
  throw makeError("E_ARG", key + " must be 0 or 1");
}

function parseId(values, key, required) {
  if (!Object.prototype.hasOwnProperty.call(values, key)) {
    if (required) throw makeError("E_ARG", "missing " + key);
    return null;
  }
  const raw = values[key];
  if (raw.length < 1 || raw.length > 32) throw makeError("E_RANGE", "id length out of range");
  for (const ch of raw) {
    if (!(isAsciiAlpha(ch) || isAsciiDigit(ch) || ch === "_" || ch === "-")) {
      throw makeError("E_ARG", "id contains forbidden characters");
    }
  }
  return raw;
}

function rejectUnknown(values, allowed) {
  for (const key of Object.keys(values)) {
    if (!allowed.has(key)) throw makeError("E_ARG", "unknown key " + key);
  }
}

module.exports = {
  makeError,
  tokenize,
  parseInteger,
  parseBool,
  parseId,
  rejectUnknown,
};
