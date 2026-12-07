"use strict";

const INT_PATTERN = /^-?[0-9]+$/;
const ID_PATTERN = /^[A-Za-z0-9_]{1,12}$/;

function decodeInt(text) {
  if (typeof text !== "string" || !INT_PATTERN.test(text)) {
    return undefined;
  }
  return Number(text);
}

function isValidId(text) {
  return ID_PATTERN.test(text);
}

function hasKey(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key);
}

function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (allowed.indexOf(key) < 0) {
      return true;
    }
  }
  return false;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { cmd: "", args: Object.create(null), error: null };
  }
  const cmd = parts[0].toUpperCase();
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      return { cmd: "", args: Object.create(null), error: "ARG_SYNTAX" };
    }
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (!key || !value || hasKey(args, key)) {
      return { cmd: "", args: Object.create(null), error: "ARG_SYNTAX" };
    }
    args[key] = value;
  }
  return { cmd, args, error: null };
}

module.exports = { decodeInt, isValidId, hasKey, rejectUnknown, tokenize };
