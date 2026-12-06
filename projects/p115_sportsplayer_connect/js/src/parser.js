"use strict";

const ID_MAX_LEN = 12;
const SPORT_MAX_LEN = 8;
const CLOCK_MAX = 1440;
const SKILL_LOW = 1;
const SKILL_HIGH = 10;
const INT_CAP = 100000000;


function splitTokens(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}


function isBlank(line) {
  return line.trim().length === 0;
}


function isComment(line) {
  return line.trim().startsWith("#");
}


function isAsciiLetter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}


function isAsciiDigit(ch) {
  return ch >= "0" && ch <= "9";
}


function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  let sign = 1;
  let body = text;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (!isAsciiDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > INT_CAP) {
      return null;
    }
  }
  return sign * value;
}


function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}


function validId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > ID_MAX_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch === "_" || isAsciiLetter(ch) || isAsciiDigit(ch)) {
      continue;
    }
    return false;
  }
  return true;
}


function validSport(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > SPORT_MAX_LEN) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!isAsciiLetter(text[i])) {
      return false;
    }
  }
  return true;
}


function normalizeSport(text) {
  if (typeof text !== "string") {
    return "";
  }
  return text.toUpperCase();
}


module.exports = {
  ID_MAX_LEN,
  SPORT_MAX_LEN,
  CLOCK_MAX,
  SKILL_LOW,
  SKILL_HIGH,
  splitTokens,
  isBlank,
  isComment,
  parseInteger,
  inRange,
  validId,
  validSport,
  normalizeSport,
};
