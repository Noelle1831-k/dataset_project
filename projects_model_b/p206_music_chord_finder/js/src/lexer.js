"use strict";

const COMMAND_SPLIT = /\s+/;
const NUMBER_PATTERN = /^[+-]?[0-9]+$/;

function splitPair(token) {
  const index = token.indexOf("=");
  if (index <= 0 || index === token.length - 1) {
    return null;
  }
  return [token.slice(0, index), token.slice(index + 1)];
}

function parseIntStrict(text, low, high) {
  if (typeof text !== "string" || !NUMBER_PATTERN.test(text)) {
    return null;
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function decodeLine(raw) {
  const text = raw.trim();
  if (text.length === 0) {
    return { kind: "empty" };
  }
  const tokens = text.split(COMMAND_SPLIT);
  const head = tokens[0];
  if (head.includes("=")) {
    return { kind: "error", code: "ERR SYNTAX" };
  }
  const args = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const pair = splitPair(tokens[index]);
    if (pair === null || Object.prototype.hasOwnProperty.call(args, pair[0])) {
      return { kind: "error", code: "ERR SYNTAX" };
    }
    args[pair[0]] = pair[1];
  }
  return { kind: "command", command: head.toUpperCase(), args };
}

module.exports = { decodeLine, parseIntStrict };
