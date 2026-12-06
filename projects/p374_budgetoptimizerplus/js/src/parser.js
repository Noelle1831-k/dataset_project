"use strict";

const MAX_MONEY = 1000000000;
const MAX_BALANCE = 1000000000000;
const MAX_ID = 1000000;
const MAX_DAY = 365;
const MAX_CATEGORY = 16;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigits(text) {
  if (!text) {
    return false;
  }
  const start = text[0] === "+" || text[0] === "-" ? 1 : 0;
  if (start === text.length) {
    return false;
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseBounded(text, limit) {
  if (!isDigits(text)) {
    return null;
  }
  const value = Number(text);
  if (value < 0 || value > limit) {
    return null;
  }
  return value;
}

function parseId(text) {
  const value = parseBounded(text, MAX_ID);
  if (value === null || value === 0) {
    return null;
  }
  return value;
}

function parseMoney(text) {
  return parseBounded(text, MAX_MONEY);
}

function parseDay(text) {
  const value = parseBounded(text, MAX_DAY);
  if (value === null || value === 0) {
    return null;
  }
  return value;
}

function validCategory(text) {
  if (text.length === 0 || text.length > MAX_CATEGORY) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!lower && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function argCount(args, expected) {
  return args.length === expected;
}

module.exports = {
  MAX_MONEY,
  MAX_BALANCE,
  MAX_ID,
  MAX_DAY,
  splitLine,
  isDigits,
  parseBounded,
  parseId,
  parseMoney,
  parseDay,
  validCategory,
  argCount,
};
