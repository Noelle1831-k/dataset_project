"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeInteger(token, low, high, code = "BAD_ARG") {
  if (!/^[0-9]+$/.test(token)) {
    throw new CommandError(code);
  }
  if (token.length > 1 && token[0] === "0") {
    throw new CommandError(code);
  }
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CommandError(code);
  }
  return value;
}

function decodeWord(token, allowed, code) {
  if (!allowed.includes(token)) {
    throw new CommandError(code);
  }
  return token;
}

function decodeOptions(tokens) {
  const options = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 1 || at !== token.lastIndexOf("=") || at === token.length - 1) {
      throw new CommandError("BAD_OPTION");
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(options, key)) {
      throw new CommandError("BAD_OPTION");
    }
    options[key] = value;
  }
  return options;
}

module.exports = { CommandError, tokenize, decodeInteger, decodeWord, decodeOptions };
