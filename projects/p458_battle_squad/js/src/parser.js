"use strict";

const ROLES = ["TANK", "DPS", "SUPPORT"];

function splitLine(line) {
  const text = line.trim();
  if (text === "") {
    return null;
  }
  return text.split(/\s+/);
}

function parseInteger(token, low, high) {
  if (!token) {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  for (let i = start; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseRole(token) {
  for (let i = 0; i < ROLES.length; i += 1) {
    if (token === ROLES[i]) {
      return ROLES[i];
    }
  }
  return null;
}

function parseCommand(token) {
  return token.toUpperCase();
}

function isAll(token) {
  return token === "ALL";
}

module.exports = {
  ROLES,
  splitLine,
  parseInteger,
  parseRole,
  parseCommand,
  isAll,
};
