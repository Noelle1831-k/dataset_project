"use strict";

const MAX_TS = 1000000;
const MAX_BUDGET = 1000000;
const MAX_NAME = 16;
const NAME_PATTERN = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const parts = line.replace(/\t/g, " ").split(" ");
  const tokens = [];
  for (let index = 0; index < parts.length; index += 1) {
    if (parts[index].length > 0) {
      tokens.push(parts[index]);
    }
  }
  return tokens;
}

function toInt(text) {
  if (text.length === 0) {
    return null;
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseRange(text, low, high) {
  const value = toInt(text);
  if (value === null) {
    return { ok: false, value: 0, error: "ERR TYPE" };
  }
  if (value < low || value > high) {
    return { ok: false, value: 0, error: "ERR RANGE" };
  }
  return { ok: true, value: value, error: "" };
}

function parseId(text) {
  return parseRange(text, 1, MAX_TS);
}

function validName(text) {
  if (text.length < 1 || text.length > MAX_NAME) {
    return false;
  }
  return NAME_PATTERN.test(text);
}

module.exports = {
  MAX_TS: MAX_TS,
  MAX_BUDGET: MAX_BUDGET,
  MAX_NAME: MAX_NAME,
  tokenize: tokenize,
  toInt: toInt,
  parseRange: parseRange,
  parseId: parseId,
  validName: validName
};
