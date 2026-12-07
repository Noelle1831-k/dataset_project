// Protocol tokenization and strict scalar decoders.
"use strict";

const MAX_AMOUNT = 1000000000;
const MAX_STEPS = 1000;
const ID_PATTERN = /^[A-Za-z0-9_-]{1,24}$/;
const DIGIT_PATTERN = /^[0-9]{1,10}$/;

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function expectArity(args, low, high = low) {
  if (args.length < low || args.length > high) {
    throw new CommandError("SYNTAX");
  }
}

function decodeId(token) {
  if (typeof token !== "string" || !ID_PATTERN.test(token)) {
    throw new CommandError("ARG");
  }
  return token;
}

function decodeCategory(token) {
  return decodeId(token);
}

function decodeScope(token) {
  return token === "*" ? "*" : decodeCategory(token);
}

function decodeUnsigned(token, maximum) {
  if (!DIGIT_PATTERN.test(token)) {
    throw new CommandError("ARG");
  }
  const value = parseInt(token, 10);
  if (!Number.isFinite(value) || value < 0 || value > maximum) {
    throw new CommandError("RANGE");
  }
  return value;
}

function decodeAmount(token) {
  return decodeUnsigned(token, MAX_AMOUNT);
}

function decodeSteps(token) {
  return decodeUnsigned(token, MAX_STEPS);
}

function decodeTop(token) {
  return decodeUnsigned(token, MAX_STEPS);
}

function parseLine(line) {
  const tokens = tokenize(line);
  const command = (tokens[0] || "").toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    throw new CommandError("SYNTAX");
  }
  return { command, args: tokens.slice(1) };
}

module.exports = {
  CommandError, MAX_AMOUNT, MAX_STEPS, tokenize, expectArity, decodeId,
  decodeCategory, decodeScope, decodeAmount, decodeSteps, decodeTop, parseLine,
};
