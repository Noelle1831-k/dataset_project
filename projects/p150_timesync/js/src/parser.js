"use strict";

// Line tokenizer and strict decimal integer parsing helpers.

const LIMIT = 1000000000;
const ERR_ARGS = "ERR ARGS";

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function isBlank(line) {
  return line.trim() === "";
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let body = text;
  let negative = false;
  if (body[0] === "-") {
    negative = true;
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    value = value * 10 + (body.charCodeAt(i) - 48);
    if (value > LIMIT) {
      return null;
    }
  }
  return negative ? -value : value;
}

function parseUint(text) {
  const value = parseIntStrict(text);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function needArgs(parts, count) {
  return parts.length >= count;
}

function joinTitle(parts, head) {
  if (parts.length <= head) {
    return "";
  }
  return parts.slice(head).join(" ").trim();
}

function validTitle(title) {
  if (title === "" || title.length > 64) {
    return false;
  }
  for (const ch of title) {
    if (ch.charCodeAt(0) < 32) {
      return false;
    }
  }
  return true;
}

module.exports = {
  LIMIT,
  ERR_ARGS,
  tokenize,
  isBlank,
  parseIntStrict,
  parseUint,
  needArgs,
  joinTitle,
  validTitle,
};
