"use strict";

function makeError(code, detail) {
  const error = new Error(detail || code);
  error.code = code;
  return error;
}

function isAsciiLetter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isAsciiDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: "", args: Object.create(null) };
  }
  const command = parts[0].toUpperCase();
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const pieces = part.split("=");
    if (pieces.length !== 2 || pieces[0] === "" || pieces[1] === "") {
      throw makeError("SYNTAX", "argument must be key=value");
    }
    const key = pieces[0];
    for (const ch of key) {
      if (!isAsciiLetter(ch)) {
        throw makeError("KEY", "invalid key");
      }
    }
    const lowered = key.toLowerCase();
    if (Object.prototype.hasOwnProperty.call(args, lowered)) {
      throw makeError("KEY", "duplicate key");
    }
    args[lowered] = pieces[1];
  }
  return { command, args };
}

function decodeInt(text, low, high) {
  if (!text) {
    throw makeError("VALUE", "empty integer");
  }
  const start = text[0] === "-" ? 1 : 0;
  if (start === text.length) {
    throw makeError("VALUE", "missing digits");
  }
  for (let index = start; index < text.length; index += 1) {
    if (!isAsciiDigit(text[index])) {
      throw makeError("VALUE", "non-decimal integer");
    }
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    throw makeError("VALUE", "integer out of range");
  }
  return value === 0 ? 0 : value;
}

function decodeId(text) {
  const ident = text.toLowerCase();
  if (ident.length < 1 || ident.length > 24) {
    throw makeError("ID", "id length");
  }
  for (const ch of ident) {
    if (!(isAsciiLetter(ch) || isAsciiDigit(ch) || ch === "_" || ch === "-")) {
      throw makeError("ID", "id character");
    }
  }
  return ident;
}

function decodeName(text) {
  if (text.length < 1 || text.length > 24) {
    throw makeError("NAME", "name length");
  }
  for (const ch of text) {
    if (!(isAsciiLetter(ch) || isAsciiDigit(ch) || "_-.".includes(ch))) {
      throw makeError("NAME", "name character");
    }
  }
  return text;
}

function decodeGroup(text) {
  const group = text.toUpperCase();
  if (group !== "X" && group !== "Y" && group !== "Z") {
    throw makeError("GROUP", "unknown group");
  }
  return group;
}

function decodeMethod(text) {
  const method = text.toLowerCase();
  if (method !== "pearson" && method !== "spearman") {
    throw makeError("METHOD", "unknown method");
  }
  return method;
}

function optionalInt(args, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return fallback;
  }
  return decodeInt(args[key], low, high);
}

function requireArg(args, key) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    throw makeError("VALUE", "missing " + key);
  }
  return args[key];
}

function rejectUnknown(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw makeError("ARG", "unknown argument " + key);
    }
  }
}

module.exports = {
  makeError,
  tokenize,
  decodeInt,
  decodeId,
  decodeName,
  decodeGroup,
  decodeMethod,
  optionalInt,
  requireArg,
  rejectUnknown,
};
