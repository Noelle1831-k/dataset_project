"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function isIdentifier(text, maxLength) {
  if (typeof text !== "string" || text.length === 0 || text.length > maxLength) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function decodeInt(text) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isInteger(value) ? value : null;
}

function hasOwn(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function validateKeys(fields, required, optional) {
  const extras = optional || [];
  const allowed = new Set(required.concat(extras));
  for (const key of required) {
    if (!hasOwn(fields, key)) {
      return "ERR ARG";
    }
  }
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      return "ERR ARG";
    }
  }
  return null;
}

function parseLine(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { parsed: null, error: null };
  }
  const command = tokens[0];
  if (!/^[A-Z]+$/.test(command)) {
    return { parsed: null, error: "ERR SYNTAX" };
  }
  const fields = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const splitAt = token.indexOf("=");
    if (splitAt <= 0 || splitAt === token.length - 1) {
      return { parsed: null, error: "ERR SYNTAX" };
    }
    const key = token.slice(0, splitAt);
    const value = token.slice(splitAt + 1);
    if (!/^[a-z]+$/.test(key) || hasOwn(fields, key)) {
      return { parsed: null, error: "ERR SYNTAX" };
    }
    fields[key] = value;
  }
  return { parsed: { command, fields }, error: null };
}

module.exports = { tokenize, isIdentifier, decodeInt, validateKeys, parseLine };
