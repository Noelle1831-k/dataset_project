"use strict";

const KEY_PATTERN = /^[a-z]{1,12}$/;
const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const DIGITS_PATTERN = /^[0-9]{1,9}$/;
const MAX_FIELDS = 4;

function tokenize(line) {
  const parts = line.split(/\s+/).filter((part) => part.length > 0);
  if (parts.length === 0) {
    return null;
  }
  const command = parts[0].toUpperCase();
  if (parts.length - 1 > MAX_FIELDS) {
    return null;
  }
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const splitAt = part.indexOf("=");
    if (splitAt < 0 || part.indexOf("=", splitAt + 1) >= 0) {
      return null;
    }
    const key = part.slice(0, splitAt);
    const value = part.slice(splitAt + 1);
    if (!KEY_PATTERN.test(key) || value.length === 0) {
      return null;
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return null;
    }
    fields[key] = value;
  }
  return { command, fields };
}

function checkShape(fields, allowed, required) {
  const keys = Object.keys(fields);
  for (let index = 0; index < keys.length; index += 1) {
    if (allowed.indexOf(keys[index]) < 0) {
      return "SYNTAX";
    }
  }
  for (let index = 0; index < required.length; index += 1) {
    if (!Object.prototype.hasOwnProperty.call(fields, required[index])) {
      return "SYNTAX";
    }
  }
  return null;
}

function decodeId(text) {
  if (typeof text !== "string" || !ID_PATTERN.test(text)) {
    return null;
  }
  return text;
}

function decodeInt(text) {
  if (typeof text !== "string" || !DIGITS_PATTERN.test(text)) {
    return null;
  }
  if (text.length > 1 && text[0] === "0") {
    return null;
  }
  return parseInt(text, 10);
}

module.exports = { tokenize, checkShape, decodeId, decodeInt };
