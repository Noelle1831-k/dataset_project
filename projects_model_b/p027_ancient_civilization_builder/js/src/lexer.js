"use strict";

const MAX_INT = 1000000000;
const MAX_ID_LEN = 16;
const ID_PATTERN = /^[a-z][a-z0-9_]{0,15}$/;

class LexError extends Error {
  constructor(code, detail = "") {
    super(code);
    this.code = code;
    this.detail = detail;
  }
}

function tokenize(line) {
  const parts = line.trim().split(" ");
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseInteger(text, lo = 0, hi = MAX_INT) {
  if (typeof text !== "string" || text.length === 0 || text.length > 12) {
    throw new LexError("TYPE", String(text));
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      throw new LexError("TYPE", text);
    }
  }
  const value = parseInt(text, 10);
  if (!Number.isFinite(value) || value < lo || value > hi) {
    throw new LexError("RANGE", text);
  }
  return value;
}

function parseIdent(text) {
  if (typeof text !== "string" || !ID_PATTERN.test(text) || text.length > MAX_ID_LEN) {
    throw new LexError("ARG", String(text));
  }
  return text;
}

function splitFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const eq = token.indexOf("=");
    if (eq <= 0 || eq === token.length - 1) {
      throw new LexError("SYNTAX", token);
    }
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("SYNTAX", token);
    }
    fields[key] = value;
  }
  return fields;
}

function parseLine(line, allowed, required = []) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    throw new LexError("SYNTAX", "empty");
  }
  const verb = tokens[0];
  if (verb.indexOf("=") !== -1 || verb.length > 8) {
    throw new LexError("SYNTAX", verb);
  }
  for (const ch of verb) {
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (!lower && !upper) {
      throw new LexError("SYNTAX", verb);
    }
  }
  const fields = splitFields(tokens.slice(1));
  for (const key of Object.keys(fields)) {
    if (allowed.indexOf(key) === -1) {
      throw new LexError("SYNTAX", key);
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("ARG", key);
    }
  }
  return { verb: verb.toUpperCase(), fields };
}

function parseChoice(value, choices) {
  if (choices.indexOf(value) === -1) {
    throw new LexError("ARG", String(value));
  }
  return value;
}

module.exports = {
  MAX_INT,
  LexError,
  tokenize,
  parseInteger,
  parseIdent,
  splitFields,
  parseLine,
  parseChoice,
};
