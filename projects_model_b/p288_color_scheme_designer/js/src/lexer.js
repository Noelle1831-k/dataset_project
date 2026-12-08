"use strict";

const COMMANDS = ["DEFINE", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT"];
const ROLES = ["primary", "accent", "neutral", "background", "text"];
const HEX_DIGITS = "0123456789ABCDEF";

function splitTokens(line) {
  const text = line.trim();
  if (text.length === 0 || text.startsWith("#")) {
    return [];
  }
  return text.split(/\s+/);
}

function decodeInt(token, low, high) {
  if (!/^[+-]?\d+$/.test(token)) {
    return undefined;
  }
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return undefined;
  }
  return value;
}

function decodeId(token) {
  if (!/^[a-z0-9_]{1,12}$/.test(token)) {
    return undefined;
  }
  return token;
}

function decodeHex(token) {
  const body = token.startsWith("#") ? token.slice(1) : token;
  if (body.length !== 6) {
    return undefined;
  }
  const upper = body.toUpperCase();
  for (const char of upper) {
    if (!HEX_DIGITS.includes(char)) {
      return undefined;
    }
  }
  return `#${upper}`;
}

function decodeRole(token) {
  const role = token.toLowerCase();
  return ROLES.includes(role) ? role : undefined;
}

function checkArity(command, count) {
  if (command === "DEFINE" || command === "FILTER") {
    return count === 3;
  }
  if (command === "UPDATE") {
    return count === 2 || count === 3;
  }
  if (command === "REMOVE" || command === "ROLLBACK" || command === "LEADERBOARD") {
    return count === 1;
  }
  return count === 0;
}

function classify(tokens) {
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = {
  COMMANDS, ROLES, splitTokens, decodeInt, decodeId, decodeHex,
  decodeRole, checkArity, classify,
};
