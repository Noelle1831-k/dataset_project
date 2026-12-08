"use strict";

// Line tokenizer plus strict typed decoders shared by every command.

function lexLine(line) {
  const raw = line.trim().split(/\s+/);
  return raw.filter((token) => token.length > 0);
}

function makeError(code, field, value) {
  return { code, field, value: String(value) };
}

function parseInteger(text, low, high, field) {
  let sign = 1;
  let body = text;
  if (body.startsWith("+") || body.startsWith("-")) {
    if (body.startsWith("-")) {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    throw makeError("ARG", field, text);
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      throw makeError("ARG", field, text);
    }
  }
  const value = sign * parseInt(body, 10);
  if (value < low || value > high) {
    throw makeError("RANGE", field, text);
  }
  return value;
}

function expectArity(tokens, low, high, field = "argc") {
  const count = tokens.length;
  if (count < low || count > high) {
    throw makeError("ARG", field, count);
  }
  return count;
}

function isIdent(text, maxLen) {
  if (typeof text !== "string" || text.length === 0 || text.length > maxLen) {
    return false;
  }
  for (const ch of text) {
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (!digit && !lower && !upper && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function decodeId(text) {
  return parseInteger(text, 1, 999999, "id");
}

function decodeDelta(text) {
  return parseInteger(text, -500, 500, "delta");
}

function decodeLimit(text, low, high, field) {
  return parseInteger(text, low, high, field);
}

function decodeName(text) {
  if (!isIdent(text, 16)) {
    throw makeError("ARG", "name", text);
  }
  return text;
}

function decodeGame(text) {
  if (!isIdent(text, 12)) {
    throw makeError("ARG", "game", text);
  }
  return text;
}

module.exports = {
  lexLine,
  makeError,
  parseInteger,
  expectArity,
  isIdent,
  decodeId,
  decodeDelta,
  decodeLimit,
  decodeName,
  decodeGame,
};
