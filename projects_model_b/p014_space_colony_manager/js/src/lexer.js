"use strict";

const INT_PATTERN = /^-?[0-9]+$/;

class ParseError extends Error {
  constructor(message) {
    super(message);
    this.name = "ParseError";
    this.message = message;
  }
}

function decodeLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[0] === "" || pieces[1] === "") {
      throw new ParseError("SYNTAX");
    }
    const key = pieces[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ParseError("SYNTAX");
    }
    args[key] = pieces[1];
  }
  return { command, args };
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !INT_PATTERN.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isInteger(value)) {
    return null;
  }
  if (low !== undefined && value < low) {
    return null;
  }
  if (high !== undefined && value > high) {
    return null;
  }
  return value;
}

function requireKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new ParseError("ARG");
    }
  }
  return true;
}

module.exports = { ParseError, decodeLine, decodeInt, requireKeys };
