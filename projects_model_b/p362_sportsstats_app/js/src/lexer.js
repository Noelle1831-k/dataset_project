"use strict";

class ProtocolError extends Error {
  constructor(code, detail) {
    super(code + (detail ? " " + detail : ""));
    this.code = code;
    this.detail = detail || "";
  }
}

function splitLine(line) {
  const stripped = line.trim();
  if (!stripped) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseFields(tokens) {
  if (tokens.length === 0) {
    throw new ProtocolError("SYNTAX", "empty");
  }
  const command = tokens[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    if (token.split("=").length !== 2) {
      throw new ProtocolError("SYNTAX", "token=" + token);
    }
    const parts = token.split("=");
    const key = parts[0].toLowerCase();
    const value = parts[1];
    if (!key || !value) {
      throw new ProtocolError("SYNTAX", "token=" + token);
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("SYNTAX", "duplicate=" + key);
    }
    fields[key] = value;
  }
  return { command, fields };
}

function parseIntStrict(text, low, high, key) {
  if (!text) {
    throw new ProtocolError("ARG", key + "=" + text);
  }
  let start = 0;
  if (text[0] === "-") {
    start = 1;
  }
  if (start >= text.length) {
    throw new ProtocolError("ARG", key + "=" + text);
  }
  for (let index = start; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      throw new ProtocolError("ARG", key + "=" + text);
    }
  }
  const value = Number(text);
  if (value < low || value > high) {
    throw new ProtocolError("RANGE", key + "=" + text);
  }
  return value;
}

function validIdent(text, maximum) {
  const limit = maximum || 24;
  if (!text || text.length > limit) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const ch = text[index];
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!letter && !digit && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function ident(text, key, maximum) {
  if (!validIdent(text, maximum)) {
    throw new ProtocolError("ARG", key + "=" + text);
  }
  return text;
}

function requireFields(fields, names) {
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(fields, name)) {
      throw new ProtocolError("ARG", "missing=" + name);
    }
  }
}

function rejectUnknown(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw new ProtocolError("SYNTAX", "key=" + key);
    }
  }
}

module.exports = {
  ProtocolError,
  splitLine,
  parseFields,
  parseIntStrict,
  validIdent,
  ident,
  requireFields,
  rejectUnknown,
};
