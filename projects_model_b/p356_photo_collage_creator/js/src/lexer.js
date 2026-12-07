"use strict";

const { EngineError } = require("./domain");

const ID_PATTERN = /^[A-Za-z0-9_-]{1,16}$/;
const UINT_PATTERN = /^[0-9]+$/;
const FIELD_PATTERN = /^[A-Za-z_][A-Za-z0-9_]*$/;

function tokenize(raw) {
  const trimmed = raw.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeCommand(token) {
  if (!/^[A-Z]+$/.test(token)) {
    throw new EngineError("SYNTAX");
  }
  return token;
}

function decodeId(token) {
  if (!ID_PATTERN.test(token)) {
    throw new EngineError("TYPE");
  }
  return token;
}

function decodeUint(token, label, maximum) {
  if (!UINT_PATTERN.test(token)) {
    throw new EngineError("TYPE");
  }
  let value = 0;
  for (let index = 0; index < token.length; index += 1) {
    value = value * 10 + Number(token[index]);
    if (value > maximum) {
      throw new EngineError("RANGE");
    }
  }
  return value;
}

function decodeSmallUint(token, label, maximum) {
  return decodeUint(token, label, maximum);
}

function decodeField(token) {
  if (!FIELD_PATTERN.test(token)) {
    throw new EngineError("ARG");
  }
  return token.toLowerCase();
}

function requireArity(tokens, count) {
  if (tokens.length !== count) {
    throw new EngineError("SYNTAX");
  }
  return tokens;
}

module.exports = {
  tokenize,
  decodeCommand,
  decodeId,
  decodeUint,
  decodeSmallUint,
  decodeField,
  requireArity,
};
