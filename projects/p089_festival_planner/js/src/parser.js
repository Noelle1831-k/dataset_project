"use strict";

const GENRES = ["classical", "electro", "folk", "hiphop", "jazz", "metal", "pop", "rock"];
const INT32_MAX = 2147483647;

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let index = 0; index < line.length; index += 1) {
    const ch = line[index];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\v") {
      if (current !== "") {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    tokens.push(current);
  }
  return tokens;
}

function parseInteger(text) {
  if (text === null || text === undefined || text === "") {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    index = 1;
  } else if (text[0] === "+") {
    index = 1;
  }
  if (index >= text.length) {
    return null;
  }
  let value = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > INT32_MAX) {
      return null;
    }
    index += 1;
  }
  return sign * value;
}

function validId(text) {
  if (text === null || text === undefined) {
    return false;
  }
  if (text.length === 0 || text.length > 31) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const digit = ch >= "0" && ch <= "9";
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    if (!digit && !letter && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validGenre(text) {
  for (let index = 0; index < GENRES.length; index += 1) {
    if (GENRES[index] === text) {
      return true;
    }
  }
  return false;
}

function parseCommand(tokens) {
  if (tokens.length === 0) {
    return { command: "", args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = {
  GENRES,
  INT32_MAX,
  tokenize,
  parseInteger,
  validId,
  validGenre,
  parseCommand
};
