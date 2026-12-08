"use strict";
/** Token decoding, identifier checks, and bounded integer validation. */
const LOOP_ID = /^[a-z][a-z0-9_]{0,11}$/;

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(token, low, high) {
  if (!/^(?:-?\d+)$/.test(token)) {
    throw new InputError("ERR SYNTAX");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new InputError("ERR ARG");
  }
  return value;
}

function parseLoopId(token) {
  if (!LOOP_ID.test(token)) {
    throw new InputError("ERR ARG");
  }
  return token;
}

function parseQuality(token, choices) {
  if (!choices.includes(token)) {
    throw new InputError("ERR ARG");
  }
  return token;
}

function expectArity(tokens, count) {
  if (tokens.length !== count) {
    throw new InputError("ERR SYNTAX");
  }
}

module.exports = { InputError, tokenize, parseInteger, parseLoopId, parseQuality, expectArity };
