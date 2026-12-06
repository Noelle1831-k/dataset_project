"use strict";

const INT_LIMIT = 2147483647;

function splitFields(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function normalizeToken(raw) {
  const lower = raw.toLowerCase();
  let output = "";
  for (let index = 0; index < lower.length; index += 1) {
    const ch = lower[index];
    const alpha = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (alpha || digit || ch === "'") {
      output += ch;
    }
  }
  return output;
}

function normalizeWords(parts) {
  const words = [];
  for (let index = 0; index < parts.length; index += 1) {
    const token = normalizeToken(parts[index]);
    if (token.length > 0) {
      words.push(token);
    }
  }
  return words;
}

function joinWords(words) {
  return words.join(" ");
}

function parseInteger(token) {
  if (token.length === 0) {
    return null;
  }
  const start = token[0] === "+" || token[0] === "-" ? 1 : 0;
  if (start >= token.length) {
    return null;
  }
  let total = 0;
  for (let index = start; index < token.length; index += 1) {
    const ch = token[index];
    if (!(ch >= "0" && ch <= "9")) {
      return null;
    }
    total = total * 10 + (ch.charCodeAt(0) - 48);
    if (total > INT_LIMIT) {
      return null;
    }
  }
  return token[0] === "-" ? -total : total;
}

function positiveInt(token) {
  const value = parseInteger(token);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function validId(value) {
  if (value.length === 0 || value.length > 24) {
    return false;
  }
  for (let index = 0; index < value.length; index += 1) {
    const ch = value[index];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const fields = splitFields(line);
  if (fields.length === 0) {
    return ["", []];
  }
  return [fields[0].toUpperCase(), fields.slice(1)];
}

module.exports = {
  splitFields,
  normalizeToken,
  normalizeWords,
  joinWords,
  parseInteger,
  positiveInt,
  validId,
  parseCommand
};
