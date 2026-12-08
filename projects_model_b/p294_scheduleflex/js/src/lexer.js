"use strict";

const ID_PATTERN = /^[a-z][a-z0-9_]{0,15}$/;
const NUM_PATTERN = /^-?[0-9]{1,9}$/;
const KEY_PATTERN = /^[a-z][a-z0-9_]*$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.name = "LexError";
    this.code = code;
  }
}

function parseLine(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  const command = parts[0];
  if (!/^[A-Za-z]+$/.test(command)) {
    throw new LexError("SYNTAX");
  }
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[1]) {
      throw new LexError("SYNTAX");
    }
    const key = pieces[0];
    const value = pieces[1];
    if (!KEY_PATTERN.test(key) || Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("SYNTAX");
    }
    args[key] = value;
  }
  return { command: command.toUpperCase(), args };
}

function parseInteger(text) {
  if (!NUM_PATTERN.test(text)) {
    throw new LexError("SYNTAX");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -999999999 || value > 999999999) {
    throw new LexError("RANGE");
  }
  return value === 0 ? 0 : value;
}

function parseIdentifier(text) {
  if (!ID_PATTERN.test(text)) {
    throw new LexError("SYNTAX");
  }
  return text;
}

function requireKeys(args, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      throw new LexError("SYNTAX");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new LexError("SYNTAX");
    }
  }
  return args;
}

module.exports = { LexError, parseLine, parseInteger, parseIdentifier, requireKeys };
