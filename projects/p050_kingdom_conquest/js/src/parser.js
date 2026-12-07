"use strict";

const COMMANDS = [
  "INIT", "BUILD", "TRAIN", "TICK", "RAID", "UNDO", "QUERY", "RANK", "STATS", "QUIT",
];

function tokenize(line) {
  const parts = line.split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return [];
  }
  return parts;
}

function isUnsigned(token) {
  if (token.length === 0) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseIntStrict(token, low, high) {
  let body = token;
  let sign = 1;
  if (body.charAt(0) === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body.charAt(0) === "+") {
    body = body.slice(1);
  }
  if (!isUnsigned(body)) {
    return null;
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseCommand(token) {
  const name = token.toUpperCase();
  if (COMMANDS.indexOf(name) < 0) {
    return null;
  }
  return name;
}

function lowerToken(token) {
  return token.toLowerCase();
}

module.exports = { COMMANDS, tokenize, isUnsigned, parseIntStrict, parseCommand, lowerToken };
