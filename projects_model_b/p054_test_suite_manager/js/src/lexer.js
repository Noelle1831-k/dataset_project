"use strict";

const NAME_MAX = 16;
const DIGIT_LIMIT = 18;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitWords(line) {
  const words = [];
  let current = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current !== "") {
        words.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    words.push(current);
  }
  return words;
}

function isName(token) {
  if (token === undefined || token.length === 0 || token.length > NAME_MAX) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(token);
}

function decodeInt(token, low, high) {
  if (token === undefined || token === "") {
    throw new LexError("SYNTAX");
  }
  let start = 0;
  let negative = false;
  if (token[0] === "-" || token[0] === "+") {
    negative = token[0] === "-";
    start = 1;
  }
  const body = token.slice(start);
  if (body === "") {
    throw new LexError("SYNTAX");
  }
  if (body.length > DIGIT_LIMIT) {
    throw new LexError("RANGE");
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      throw new LexError("SYNTAX");
    }
  }
  const value = negative ? -Number(body) : Number(body);
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function decodeChoice(token, allowed) {
  if (token === undefined) {
    throw new LexError("SYNTAX");
  }
  const upper = token.toUpperCase();
  if (!allowed.includes(upper)) {
    throw new LexError("ARG");
  }
  return upper;
}

function decodeCommand(token) {
  const upper = token.toUpperCase();
  if (!/^[A-Z0-9_]+$/.test(upper)) {
    throw new LexError("SYNTAX");
  }
  return upper;
}

module.exports = { LexError, splitWords, isName, decodeInt, decodeChoice, decodeCommand };
