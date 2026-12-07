"use strict";

// Token decoding, ASCII numeric checks and protocol validation.

const ID_MAX = 24;

function protocolError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function isAsciiAlnum(ch) {
  return (ch >= "0" && ch <= "9") || (ch >= "A" && ch <= "Z") ||
    (ch >= "a" && ch <= "z");
}

function validId(text) {
  if (!text || text.length > ID_MAX || !isAsciiAlnum(text[0])) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isAsciiAlnum(text[i]) && text[i] !== "_") {
      return false;
    }
  }
  return true;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    throw protocolError("SYNTAX");
  }
  const fields = {};
  for (let i = 1; i < parts.length; i += 1) {
    const raw = parts[i];
    const at = raw.indexOf("=");
    if (at <= 0 || at === raw.length - 1) {
      throw protocolError("SYNTAX");
    }
    const key = raw.slice(0, at);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw protocolError("SYNTAX");
    }
    fields[key.toLowerCase()] = raw.slice(at + 1);
  }
  return { command: parts[0].toUpperCase(), fields };
}

function parseInteger(fields, key, low, high, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (fallback !== undefined) {
      return fallback;
    }
    throw protocolError("ARG");
  }
  const text = fields[key];
  if (!/^-?[0-9]+$/.test(text)) {
    throw protocolError("SYNTAX");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw protocolError("RANGE");
  }
  return value;
}

function parseId(fields) {
  if (!Object.prototype.hasOwnProperty.call(fields, "id")) {
    throw protocolError("ARG");
  }
  if (!validId(fields.id)) {
    throw protocolError("SYNTAX");
  }
  return fields.id;
}

function requireKeys(fields, allowed) {
  const keys = Object.keys(fields);
  for (let i = 0; i < keys.length; i += 1) {
    if (!allowed.includes(keys[i])) {
      throw protocolError("ARG");
    }
  }
}

function chooseMode(fields, allowed) {
  if (!Object.prototype.hasOwnProperty.call(fields, "mode")) {
    throw protocolError("ARG");
  }
  if (!allowed.includes(fields.mode)) {
    throw protocolError("ARG");
  }
  return fields.mode;
}

module.exports = {
  ID_MAX, protocolError, tokenize, parseInteger, parseId, requireKeys, chooseMode,
};
