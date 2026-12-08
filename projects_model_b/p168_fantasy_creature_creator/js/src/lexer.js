"use strict";

const MAX_VALUE_LEN = 16;

function makeError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function splitTokens(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseLine(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    throw makeError("SYNTAX");
  }
  const verb = tokens[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) {
      throw makeError("SYNTAX");
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw makeError("SYNTAX");
    }
    fields[key] = value;
  }
  return { verb, fields };
}

function toInt(value) {
  const match = /^[+-]?\d{1,18}$/.exec(value);
  if (match === null) {
    throw makeError("ARG");
  }
  const magnitude = parseInt(value.replace(/^[+-]/, ""), 10);
  return value[0] === "-" ? -magnitude : magnitude;
}

function boundedInt(fields, key, low, high, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) {
      throw makeError("ARG");
    }
    return null;
  }
  const number = toInt(fields[key]);
  if (number < low || number > high) {
    throw makeError("RANGE");
  }
  return number;
}

function textField(fields, key, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) {
      throw makeError("ARG");
    }
    return null;
  }
  const value = fields[key];
  if (value.length > MAX_VALUE_LEN) {
    throw makeError("ARG");
  }
  return value;
}

function tokenOk(value) {
  if (typeof value !== "string" || value.length === 0) {
    return false;
  }
  return /^[a-z0-9_]+$/.test(value);
}

function requireKeys(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw makeError("SYNTAX");
    }
  }
}

module.exports = {
  makeError,
  splitTokens,
  parseLine,
  toInt,
  boundedInt,
  textField,
  tokenOk,
  requireKeys,
};
