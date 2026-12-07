"use strict";

const INT_RE = /^[+-]?[0-9]+$/;
const KEY_RE = /^[a-z_]{1,16}$/;
const ID_RE = /^[A-Za-z][A-Za-z0-9_]{0,11}$/;
const NAME_RE = /^[A-Za-z0-9_-]{1,16}$/;

function decodeLine(line) {
  const text = line.trim();
  if (!text) {
    return { command: null, args: {}, error: null };
  }
  const tokens = text.split(/\s+/);
  const command = tokens[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(tokens[0])) {
    return { command, args: {}, error: "BAD_SYNTAX" };
  }
  const args = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=") || equals === token.length - 1) {
      return { command, args: {}, error: "BAD_SYNTAX" };
    }
    const key = token.slice(0, equals).toLowerCase();
    const value = token.slice(equals + 1);
    if (!KEY_RE.test(key)) {
      return { command, args: {}, error: "BAD_SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { command, args: {}, error: "DUPLICATE_ARG" };
    }
    args[key] = value;
  }
  return { command, args, error: null };
}

function parseBounded(value, low, high) {
  if (typeof value !== "string" || !INT_RE.test(value)) {
    return null;
  }
  const number = parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    return null;
  }
  return number;
}

function validId(value) {
  if (typeof value !== "string" || !ID_RE.test(value)) {
    return null;
  }
  return value.toUpperCase();
}

function validName(value, low = 1, high = 16) {
  if (typeof value !== "string" || value.length < low || value.length > high) {
    return null;
  }
  if (!NAME_RE.test(value)) {
    return null;
  }
  return value;
}

module.exports = { decodeLine, parseBounded, validId, validName };
