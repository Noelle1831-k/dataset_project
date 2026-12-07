"use strict";
const STOP = new Set(["EXIT", "QUIT"]);

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseBound(token, low, high) {
  if (typeof token !== "string" || !/^[-+]?\d+$/.test(token)) {
    return undefined;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return undefined;
  }
  return value;
}

function validId(token) {
  return typeof token === "string" && token.length >= 1 &&
    token.length <= 32 && /^[A-Za-z0-9_]+$/.test(token);
}

function commandOf(tokens) {
  return tokens.length === 0 ? undefined : tokens[0].toUpperCase();
}

function exactArity(tokens, count) {
  return tokens.length === count;
}

module.exports = { STOP, tokenize, parseBound, validId, commandOf, exactArity };
