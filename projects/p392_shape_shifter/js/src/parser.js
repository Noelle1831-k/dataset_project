"use strict";

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function exactCount(args, count) {
  if (args.length !== count) {
    throw new ParseError("ERR SYNTAX");
  }
}

function parseInteger(token, low, high) {
  if (!/^[+-]?\d+$/.test(token)) {
    throw new ParseError("ERR ARG");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ParseError("ERR ARG");
  }
  return value;
}

function parseInit(args) {
  exactCount(args, 3);
  const width = parseInteger(args[0], 1, 12);
  const height = parseInteger(args[1], 1, 12);
  const mask = args[2];
  if (mask.length !== width * height || !/^[01]+$/.test(mask)) {
    throw new ParseError("ERR ARG");
  }
  return { width, height, mask };
}

function parseAdd(args) {
  exactCount(args, 3);
  const id = parseInteger(args[0], 1, 999);
  const kind = args[1].toUpperCase();
  if (kind !== "S" && kind !== "T" && kind !== "C") {
    throw new ParseError("ERR ARG");
  }
  const size = parseInteger(args[2], 1, 4);
  return { id, kind, size };
}

function parsePlace(args) {
  exactCount(args, 3);
  const id = parseInteger(args[0], 1, 999);
  const x = parseInteger(args[1], -50, 50);
  const y = parseInteger(args[2], -50, 50);
  return { id, x, y };
}

function parseRotate(args) {
  exactCount(args, 1);
  return parseInteger(args[0], 1, 999);
}

function parseRemove(args) {
  exactCount(args, 1);
  return parseInteger(args[0], 1, 999);
}

function parseUndo(args) {
  if (args.length === 0) {
    return 1;
  }
  exactCount(args, 1);
  return parseInteger(args[0], 1, 99);
}

function parseEmpty(args) {
  exactCount(args, 0);
}

module.exports = {
  ParseError,
  tokenize,
  parseInit,
  parseAdd,
  parsePlace,
  parseRotate,
  parseRemove,
  parseUndo,
  parseEmpty,
};
