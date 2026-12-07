"use strict";

const SPORTS = { SOCCER: 1, BASKET: 2, HOCKEY: 1 };
const VENUES = ["HOME", "AWAY", "NEUTRAL"];
const WEATHERS = ["CLEAR", "RAIN", "WIND"];
const ACTIONS = ["ATTACK", "DEFEND", "PRESS", "REST"];
const MAX_ROSTER = 5;
const MAX_NAME_LEN = 12;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function parseStrictInt(token, low, high) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  for (let index = start; index < token.length; index += 1) {
    if (!isDigit(token[index])) {
      return null;
    }
  }
  const value = Number(token);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isAlphaNum(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  return isDigit(ch);
}

function validName(token) {
  if (token === undefined || token === null) {
    return false;
  }
  if (token.length < 1 || token.length > MAX_NAME_LEN) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const ch = token[index];
    if (!isAlphaNum(ch) && ch !== "_") {
      return false;
    }
  }
  return true;
}

function upper(token) {
  if (token === undefined || token === null) {
    return "";
  }
  return token.toUpperCase();
}

function contains(table, key) {
  for (let index = 0; index < table.length; index += 1) {
    if (table[index] === key) {
      return true;
    }
  }
  return false;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = {
  SPORTS, VENUES, WEATHERS, ACTIONS, MAX_ROSTER, MAX_NAME_LEN,
  splitLine, parseStrictInt, validName, upper, contains, clamp,
};
