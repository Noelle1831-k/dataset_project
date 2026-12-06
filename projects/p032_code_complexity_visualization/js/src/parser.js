"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseIntStrict(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let index = 0;
  if (text[0] === "+" || text[0] === "-") {
    if (text.length === 1) {
      return null;
    }
    index = 1;
  }
  for (let cursor = index; cursor < text.length; cursor += 1) {
    const code = text.charCodeAt(cursor);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function validName(name) {
  return /^[A-Za-z0-9_:.\/-]{1,32}$/.test(name);
}

function metrics(tokens) {
  if (tokens.length !== 3) {
    return null;
  }
  const loc = parseIntStrict(tokens[0]);
  const cc = parseIntStrict(tokens[1]);
  const dup = parseIntStrict(tokens[2]);
  if (loc === null || cc === null || dup === null) {
    return null;
  }
  if (loc < 1 || loc > 1000000 || cc < 1 || cc > 1000000 || dup < 0 || dup > 10000) {
    return "VALUE";
  }
  return [loc, cc, dup];
}

module.exports = { tokenize, parseIntStrict, validName, metrics };
