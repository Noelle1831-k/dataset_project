"use strict";

class ParseError extends Error {
  constructor(code, message) {
    super(message || "invalid line");
    this.code = code;
  }
}

function isBlank(line) {
  return line.trim() === "";
}

function decodeInt(text, low, high, code) {
  if (text === undefined || text === null || text === "") {
    throw new ParseError("ARG", "missing integer");
  }
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (body === "" || !/^\d+$/.test(body)) {
    throw new ParseError(code || "ARG", "integer expected");
  }
  if (body.length > 1 && body[0] === "0") {
    throw new ParseError(code || "ARG", "leading zero");
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    throw new ParseError("RANGE", "integer out of range");
  }
  return value;
}

function decodeId(text) {
  if (text === undefined || text.length < 1 || text.length > 20) {
    throw new ParseError("ARG", "bad id length");
  }
  if (!/^[A-Za-z0-9_-]+$/.test(text)) {
    throw new ParseError("ARG", "bad id character");
  }
  return text;
}

function decodeWord(text) {
  if (text === undefined || text === "" || text.length > 24) {
    throw new ParseError("ARG", "word expected");
  }
  if (!/^[a-z]+$/.test(text)) {
    throw new ParseError("ARG", "lowercase word expected");
  }
  return text;
}

function parseLine(line) {
  const pieces = line.trim().split(/\s+/);
  if (pieces.length === 0 || pieces[0] === "") {
    throw new ParseError("EMPTY", "empty command");
  }
  const command = pieces[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    throw new ParseError("SYNTAX", "bad command token");
  }
  const fields = {};
  for (let index = 1; index < pieces.length; index += 1) {
    const piece = pieces[index];
    if (piece.split("=").length !== 2) {
      throw new ParseError("SYNTAX", "key=value expected");
    }
    const [key, value] = piece.split("=");
    if (key === "" || value === "" || !/^[a-z]+$/.test(key)) {
      throw new ParseError("SYNTAX", "bad key or value");
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ParseError("DUPLICATE", "duplicate key");
    }
    fields[key] = value;
  }
  return { command, fields };
}

module.exports = {
  ParseError,
  isBlank,
  decodeInt,
  decodeId,
  decodeWord,
  parseLine
};
