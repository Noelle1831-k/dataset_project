"use strict";

const MAX_LINE = 512;
const MAX_TOKENS = 14;
const INT_PATTERN = /^-?[0-9]+$/;
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;
const LANG_PATTERN = /^[A-Z]{2,4}$/;
const KEY_PATTERN = /^[a-z][a-z0-9_]*$/;
const COMMAND_PATTERN = /^[A-Z]+$/;

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeInt(value, low, high) {
  if (!INT_PATTERN.test(value) || value.length > 12) {
    throw new InputError("ARG");
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new InputError("ARG");
  }
  return number;
}

function decodeId(value) {
  if (value.length < 1 || value.length > 24 || !ID_PATTERN.test(value)) {
    throw new InputError("ARG");
  }
  return value;
}

function decodeLang(value) {
  if (!LANG_PATTERN.test(value)) {
    throw new InputError("ARG");
  }
  return value;
}

function decodeText(value) {
  if (value.length < 1 || value.length > 48) {
    throw new InputError("ARG");
  }
  for (let index = 0; index < value.length; index += 1) {
    const code = value.charCodeAt(index);
    if (code < 33 || code > 126) {
      throw new InputError("ARG");
    }
  }
  return value;
}

function decodeChoice(value, choices) {
  if (!choices.includes(value)) {
    throw new InputError("ARG");
  }
  return value;
}

function parseLine(raw) {
  const line = raw.trim();
  if (line.length === 0) {
    return null;
  }
  if (line.length > MAX_LINE) {
    throw new InputError("SYNTAX");
  }
  const tokens = line.split(/\s+/);
  if (tokens.length > MAX_TOKENS) {
    throw new InputError("SYNTAX");
  }
  const command = tokens[0];
  if (!COMMAND_PATTERN.test(command)) {
    throw new InputError("SYNTAX");
  }
  const pairs = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      throw new InputError("SYNTAX");
    }
    const key = pieces[0];
    const value = pieces[1];
    if (!KEY_PATTERN.test(key) || value.length === 0 || Object.hasOwn(pairs, key)) {
      throw new InputError("SYNTAX");
    }
    pairs[key] = value;
  }
  return { command, pairs };
}

module.exports = {
  InputError,
  decodeInt,
  decodeId,
  decodeLang,
  decodeText,
  decodeChoice,
  parseLine,
};
