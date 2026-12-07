"use strict";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const NAME_CHARS = ID_CHARS + ".";

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function charsOk(token, allowed) {
  if (token.length === 0) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    if (allowed.indexOf(token[index]) < 0) {
      return false;
    }
  }
  return true;
}

function validId(token) {
  if (token.length < 1 || token.length > 32) {
    return false;
  }
  return charsOk(token, ID_CHARS);
}

function validName(token) {
  if (token.length < 1 || token.length > 40) {
    return false;
  }
  return charsOk(token, NAME_CHARS);
}

function isDigits(text) {
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return text.length > 0;
}

function parseInteger(token, low, high) {
  if (token === undefined || token.length === 0) {
    return { status: "BAD_ARGS", value: 0 };
  }
  let index = 0;
  let sign = 1;
  if (token[0] === "-") {
    sign = -1;
    index = 1;
  } else if (token[0] === "+") {
    index = 1;
  }
  const digits = token.slice(index);
  if (!isDigits(digits)) {
    return { status: "BAD_ARGS", value: 0 };
  }
  if (digits.length > 9) {
    return { status: "RANGE", value: 0 };
  }
  const value = sign * Number(digits);
  if (value < low || value > high) {
    return { status: "RANGE", value: 0 };
  }
  return { status: "OK", value: value };
}

function needArgs(tokens, count) {
  return tokens.length === count;
}

module.exports = {
  tokenize, validId, validName, parseInteger, needArgs
};
