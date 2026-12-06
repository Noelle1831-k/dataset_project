"use strict";

const INT_LIMIT = 1000000;
const ID_LIMIT = 16;
const ID_EXTRA = "_-.";

function tokenize(line) {
  if (!line) {
    return [];
  }
  const cleaned = line.replace(/\r/g, " ").replace(/\t/g, " ");
  return cleaned.split(" ").filter((piece) => piece !== "");
}

function splitCommand(tokens) {
  if (tokens.length === 0) {
    return { command: "", args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function isAsciiDigits(body) {
  if (body.length === 0) {
    return false;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function toInt(text) {
  if (text === undefined || text === null || text.length === 0 || text.length > 12) {
    return null;
  }
  let body = text;
  let negative = false;
  if (body[0] === "-" || body[0] === "+") {
    negative = body[0] === "-";
    body = body.slice(1);
  }
  if (!isAsciiDigits(body)) {
    return null;
  }
  const value = Number(body);
  if (value > INT_LIMIT) {
    return null;
  }
  return negative ? -value : value;
}

function isId(text) {
  if (text === undefined || text === null || text.length === 0 || text.length > ID_LIMIT) {
    return false;
  }
  for (const ch of text) {
    const low = ch.toLowerCase();
    if ((low >= "a" && low <= "z") || (ch >= "0" && ch <= "9")) {
      continue;
    }
    if (!ID_EXTRA.includes(ch)) {
      return false;
    }
  }
  return true;
}

function expectArity(args, low, high) {
  if (args.length < low) {
    return false;
  }
  return args.length <= high;
}

function parseIndex(text, limit) {
  const value = toInt(text);
  if (value === null || value < 0 || value >= limit) {
    return -1;
  }
  return value;
}

module.exports = {
  INT_LIMIT,
  tokenize,
  splitCommand,
  isAsciiDigits,
  toInt,
  isId,
  expectArity,
  parseIndex,
};
