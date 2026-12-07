"use strict";

const ID_CHARS = new Set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-");

function tokenizeLine(line) {
  const parts = line.trim().split(/\s+/);
  return parts.filter((part) => part.length > 0);
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const splitAt = token.indexOf("=");
    if (splitAt < 1 || splitAt === token.length - 1) {
      return null;
    }
    const key = token.slice(0, splitAt);
    const value = token.slice(splitAt + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return null;
    }
    fields[key] = value;
  }
  return fields;
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  const match = /^(-?)(\d+)$/.exec(text);
  if (match === null) {
    return null;
  }
  const magnitude = Number(match[2]);
  if (!Number.isSafeInteger(magnitude)) {
    return null;
  }
  return match[1] === "-" ? -magnitude : magnitude;
}

function parseBounded(text, low, high) {
  const value = parseInteger(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validIdent(text, limit) {
  if (text === undefined || text === null || text.length < 1 || text.length > limit) {
    return false;
  }
  for (const char of text) {
    if (!ID_CHARS.has(char)) {
      return false;
    }
  }
  return true;
}

function noExtraFields(fields, allowed) {
  return Object.keys(fields).every((key) => allowed.has(key));
}

module.exports = {
  tokenizeLine,
  parseFields,
  parseInteger,
  parseBounded,
  validIdent,
  noExtraFields,
};
