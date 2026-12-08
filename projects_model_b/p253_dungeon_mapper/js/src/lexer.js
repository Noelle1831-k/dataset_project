"use strict";

const COMMANDS = {
  INIT: [["width", "height", "budget"], []],
  PLACE: [["id", "kind", "x", "y", "value", "risk"], []],
  LINK: [["from", "to"], []],
  REMOVE: [["id"], []],
  QUERY: [[], ["kind", "min_value", "max_risk", "sort", "top"]],
  REPORT: [[], []],
  ROLLBACK: [[], ["steps"]],
  EXIT: [[], []],
  QUIT: [[], []],
};

class LexError extends Error {
  constructor(code, field) {
    super(code);
    this.code = code;
    this.field = field;
  }
}

function splitTokens(line) {
  // Trimmed blank/comment input is deliberately skipped by the caller.
  const text = line.trim();
  if (!text || text.startsWith("#")) {
    return undefined;
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const at = token.indexOf("=");
    if (at <= 0 || at !== token.lastIndexOf("=") || at === token.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("SYNTAX");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function isId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 12) {
    return false;
  }
  const first = text.charCodeAt(0);
  const isLetter = (first >= 65 && first <= 90) ||
    (first >= 97 && first <= 122);
  if (!isLetter) {
    return false;
  }
  for (let index = 1; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const ok = (code >= 48 && code <= 57) ||
      (code >= 65 && code <= 90) ||
      (code >= 97 && code <= 122) || code === 95;
    if (!ok) {
      return false;
    }
  }
  return true;
}

function isUint(text) {
  if (typeof text !== "string" || text.length === 0) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function decodeUint(text, field, low = 0, high = 1000000000) {
  if (!isUint(text)) {
    throw new LexError("ARG", field);
  }
  const number = Number(text);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new LexError("ARG", field);
  }
  return number;
}

function parseCommand(line) {
  const parsed = splitTokens(line);
  if (parsed === undefined) {
    return undefined;
  }
  const command = parsed.command;
  const fields = parsed.fields;
  if (!Object.prototype.hasOwnProperty.call(COMMANDS, command)) {
    throw new LexError("UNKNOWN", command);
  }
  const required = COMMANDS[command][0];
  const optional = COMMANDS[command][1];
  const allowed = required.concat(optional);
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw new LexError("ARG", key);
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("ARG", key);
    }
  }
  for (const key of ["id", "from", "to"]) {
    if (Object.prototype.hasOwnProperty.call(fields, key) &&
        !isId(fields[key])) {
      throw new LexError("ARG", key);
    }
  }
  return { command, fields };
}

function requireId(fields, key) {
  const value = fields[key];
  if (!isId(value)) {
    throw new LexError("ARG", key);
  }
  return value;
}

module.exports = {
  COMMANDS,
  LexError,
  splitTokens,
  parseCommand,
  isUint,
  isId,
  decodeUint,
  requireId,
};
