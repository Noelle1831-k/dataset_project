"use strict";

const ID_PATTERN = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(text) {
  if (text === undefined || text === null || text.length === 0) {
    throw new Error("empty integer");
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  } else if (text[0] === "+") {
    index = 1;
  }
  if (index >= text.length) {
    throw new Error("missing digits");
  }
  let value = 0;
  let digits = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      throw new Error("bad digit");
    }
    value = value * 10 + (code - 48);
    digits += 1;
    if (value > 2147483648) {
      throw new Error("overflow");
    }
    index += 1;
  }
  if (digits === 0) {
    throw new Error("missing digits");
  }
  value *= sign;
  if (value < -2147483648 || value > 2147483647) {
    throw new Error("overflow");
  }
  return value;
}

function validId(value) {
  return value.length >= 1 && value.length <= 24 && ID_PATTERN.test(value);
}

function validTitle(value) {
  return value.length >= 1 && value.length <= 40 && !/\s/.test(value);
}

module.exports = { tokenize, parseInteger, validId, validTitle };
