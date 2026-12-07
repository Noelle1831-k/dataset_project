"use strict";

// Line tokenizer, key=value decoding, and bounded value validators.
const FIELD_KEYS = {
  INIT: ["budget"],
  BUILD: ["id", "kind", "district"],
  UPGRADE: ["id"],
  DEMOLISH: ["id"],
  STEP: ["n"],
  ROLLBACK: ["n"],
  QUERY: ["mode", "kind", "district", "sort", "order", "limit"],
};

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isIntLiteral(text) {
  return text.length > 0 && text.length <= 12 && /^-[0-9]+$|^[0-9]+$/.test(text);
}

function parseFields(parts) {
  const fields = {};
  for (const part of parts) {
    const at = part.indexOf("=");
    if (at < 1 || at === part.length - 1) {
      throw new LexError("SYNTAX");
    }
    const key = part.slice(0, at);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("SYNTAX");
    }
    fields[key] = part.slice(at + 1);
  }
  return fields;
}

function parseLine(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (parts.length !== 1) {
      throw new LexError("SYNTAX");
    }
    return { command, fields: {} };
  }
  if (!Object.prototype.hasOwnProperty.call(FIELD_KEYS, command)) {
    throw new LexError("COMMAND");
  }
  const fields = parseFields(parts.slice(1));
  for (const key of Object.keys(fields)) {
    if (!FIELD_KEYS[command].includes(key)) {
      throw new LexError("SYNTAX");
    }
  }
  return { command, fields };
}

function parseIntField(fields, key, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return fallback;
  }
  const text = fields[key];
  if (!isIntLiteral(text)) {
    throw new LexError("SYNTAX");
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function parseIdent(fields, key, required = true) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    if (required) {
      throw new LexError("SYNTAX");
    }
    return null;
  }
  const text = fields[key];
  if (text.length < 1 || text.length > 16 || !/^[A-Za-z0-9_-]+$/.test(text)) {
    throw new LexError("SYNTAX");
  }
  return text;
}

function parseChoice(fields, key, valid, fallback, errorCode) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    return fallback;
  }
  const value = fields[key].toLowerCase();
  if (!valid.includes(value)) {
    throw new LexError(errorCode);
  }
  return value;
}

module.exports = {
  LexError, parseLine, parseIntField, parseIdent, parseChoice,
};
