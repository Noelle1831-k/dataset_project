"use strict";

const LIMITS = Object.freeze({
  maxTokens: 7,
  maxTokenLength: 30,
  maxIdLength: 16,
  maxNameLength: 24,
  maxCategoryLength: 16,
  maxMinute: 1000000,
  maxBudget: 1000000,
  maxRollback: 10000,
  maxLeaderboard: 1000,
});

function isAsciiAlnum(ch) {
  return (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z") ||
    (ch >= "0" && ch <= "9");
}

function isSafeChar(ch) {
  return isAsciiAlnum(ch) || ch === "_" || ch === "-" || ch === ".";
}

function splitLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return [];
  }
  const tokens = text.split(/\s+/);
  if (tokens.length > LIMITS.maxTokens) {
    return null;
  }
  for (let index = 0; index < tokens.length; index += 1) {
    if (tokens[index].length > LIMITS.maxTokenLength) {
      return null;
    }
  }
  return tokens;
}

function tokenShape(token, limit, allowPeriod) {
  if (!token || token.length > limit) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    if (allowPeriod ? !isSafeChar(ch)
      : !(isAsciiAlnum(ch) || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function validId(token) {
  return token !== "ALL" && tokenShape(token, LIMITS.maxIdLength, false);
}

function validCategory(token) {
  return token !== "ALL" &&
    tokenShape(token, LIMITS.maxCategoryLength, false);
}

function validName(token) {
  return tokenShape(token, LIMITS.maxNameLength, true);
}

function parseUInt(token, limit) {
  if (!/^[0-9]{1,12}$/.test(token)) {
    return null;
  }
  const value = parseInt(token, 10);
  return value <= limit ? value : null;
}

function decodeCommand(tokens) {
  if (!tokens || tokens.length === 0) {
    return { command: "", args: [] };
  }
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return { command, args: [] };
  }
  if (!/^[A-Z]+$/.test(command)) {
    return { command: "", args: [] };
  }
  return { command, args: tokens.slice(1) };
}

module.exports = {
  LIMITS,
  splitLine,
  validId,
  validCategory,
  validName,
  parseUInt,
  decodeCommand,
};
