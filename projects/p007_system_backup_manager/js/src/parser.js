"use strict";

const ERR_ARGS = "ERR ARGS";
const ERR_RANGE = "ERR RANGE";
const ERR_DUP = "ERR DUP";
const ERR_NOTFOUND = "ERR NOTFOUND";
const ERR_KIND = "ERR KIND";
const ERR_STATE = "ERR STATE";
const ERR_SNAP = "ERR SNAP";
const ERR_CMD = "ERR CMD";

const MAX_NAME = 24;
const MAX_SIZE = 1000000000;
const MAX_ITEMS = 2000000000;
const MIN_LIMIT = 1;
const MAX_LIMIT = 50;

function splitTokens(line) {
  return line.split(/\s+/).filter((token) => token.length > 0);
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return "";
  }
  return tokens[0].toUpperCase();
}

function validInt(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let body = text;
  if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return parseInt(body, 10);
}

function numericId(token, prefix) {
  if (typeof token !== "string" || token.length < 2) {
    return null;
  }
  if (token[0].toUpperCase() !== prefix) {
    return null;
  }
  return validInt(token.slice(1));
}

function clampLimit(limit) {
  if (limit === null) {
    return null;
  }
  if (limit < MIN_LIMIT) {
    return null;
  }
  return Math.min(limit, MAX_LIMIT);
}

function validName(name) {
  if (typeof name !== "string" || name.length === 0) {
    return false;
  }
  return name.length <= MAX_NAME;
}

function inSizeRange(size) {
  if (size === null) {
    return false;
  }
  return size >= 0 && size <= MAX_SIZE;
}

module.exports = {
  ERR_ARGS,
  ERR_RANGE,
  ERR_DUP,
  ERR_NOTFOUND,
  ERR_KIND,
  ERR_STATE,
  ERR_SNAP,
  ERR_CMD,
  MAX_NAME,
  MAX_SIZE,
  MAX_ITEMS,
  MIN_LIMIT,
  MAX_LIMIT,
  splitTokens,
  commandOf,
  validInt,
  numericId,
  clampLimit,
  validName,
  inSizeRange,
};
