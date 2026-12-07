"use strict";

const COMMANDS = new Set(["REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "INSPECT", "FILTER", "REPORT"]);

function tokenize(line) {
  return line.trim().split(/\s+/).filter((piece) => piece.length > 0);
}

function commandOf(tokens) {
  if (tokens.length === 0) {
    return undefined;
  }
  return COMMANDS.has(tokens[0]) ? tokens[0] : undefined;
}

function parseUint(token, limit) {
  if (typeof token !== "string" || token.length === 0 || token.length > 14) {
    return null;
  }
  if (!/^[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value > limit) {
    return null;
  }
  return value;
}

function validId(token) {
  return typeof token === "string" && /^[a-z0-9_-]{1,16}$/.test(token);
}

function validCategory(token) {
  return typeof token === "string" && /^[a-z0-9]{1,12}$/.test(token);
}

function decodeAmount(token) {
  return parseUint(token, 1000000000000);
}

function decodeRetention(token) {
  return parseUint(token, 36500);
}

function decodeSecurity(token) {
  const value = parseUint(token, 5);
  return value !== null && value >= 1 ? value : null;
}

function decodeSteps(token) {
  const value = parseUint(token, 1000);
  return value !== null && value >= 1 ? value : null;
}

function decodeDay(token) {
  return parseUint(token, 36500);
}

function decodeTopK(token) {
  const value = parseUint(token, 10);
  return value !== null && value >= 1 ? value : null;
}

function decodeLimit(token) {
  return parseUint(token, 100);
}

module.exports = {
  tokenize, commandOf, parseUint, validId, validCategory,
  decodeAmount, decodeRetention, decodeSecurity, decodeSteps, decodeDay, decodeTopK, decodeLimit,
};
