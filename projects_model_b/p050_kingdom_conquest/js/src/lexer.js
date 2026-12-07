"use strict";

const MAX_LINE = 400;
const MAX_TOKEN = 48;
const INT_LIMIT = 1000000000;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isLetter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isKey(text) {
  if (text.length === 0) return false;
  for (const ch of text) {
    if (!isLetter(ch) && ch !== "_") return false;
  }
  return true;
}

function parseIntToken(text) {
  if (text.length === 0 || text.length > 24) throw new LexError("SYNTAX");
  const body = text[0] === "-" ? text.slice(1) : text;
  if (body.length === 0) throw new LexError("SYNTAX");
  for (const ch of body) {
    if (!isDigit(ch)) throw new LexError("SYNTAX");
  }
  const value = Number(text);
  if (value < -INT_LIMIT || value > INT_LIMIT) throw new LexError("RANGE");
  return value;
}

function parseWord(text) {
  if (text.length === 0 || text.length > MAX_TOKEN) throw new LexError("SYNTAX");
  for (const ch of text) {
    if (!isLetter(ch) && !isDigit(ch) && ch !== "_") throw new LexError("SYNTAX");
  }
  return text.toLowerCase();
}

function parseLine(line) {
  if (line.length > MAX_LINE) throw new LexError("SYNTAX");
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") return null;
  const command = parts[0].toUpperCase();
  for (const ch of command) {
    if (!isLetter(ch)) throw new LexError("SYNTAX");
  }
  const args = {};
  for (const token of parts.slice(1)) {
    const pieces = token.split("=");
    if (token.length > MAX_TOKEN || pieces.length !== 2) throw new LexError("SYNTAX");
    const key = pieces[0].toLowerCase();
    if (!isKey(key) || pieces[1].length === 0) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("ARG");
    args[key] = pieces[1];
  }
  return { command, args };
}

module.exports = { LexError, parseIntToken, parseLine, parseWord };
