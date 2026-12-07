// Line tokenizer and typed decoders for the referee protocol.
const KEY_VALUE = /^([A-Za-z][A-Za-z0-9_]*)=(\S+)$/;
const TEAM_ID = /^[a-z0-9]{1,16}$/;
const INT_TOKEN = /^\d{1,9}$/;

class LexError extends Error {
  constructor(code, detail) {
    super(code);
    this.code = code;
    this.detail = detail === undefined ? "" : detail;
  }
}

function splitLine(raw) {
  const text = String(raw).trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  return { word: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function decodePairs(tokens, allowed) {
  const fields = {};
  for (const token of tokens) {
    const match = KEY_VALUE.exec(token);
    if (match === null) {
      throw new LexError("SYNTAX", token);
    }
    const key = match[1].toLowerCase();
    if (!allowed.includes(key)) {
      throw new LexError("UNKNOWN", key);
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("DUP", key);
    }
    fields[key] = match[2];
  }
  return fields;
}

function decodeInt(fields, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new LexError("ARG", key);
  }
  const token = fields[key];
  if (!INT_TOKEN.test(token)) {
    throw new LexError("ARG", token);
  }
  const value = parseInt(token, 10);
  if (!Number.isInteger(value) || value < low || value > high) {
    throw new LexError("RANGE", token);
  }
  return value;
}

function decodeTeam(fields, key) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new LexError("ARG", key);
  }
  const token = fields[key];
  if (!TEAM_ID.test(token)) {
    throw new LexError("ARG", token);
  }
  return token;
}

function decodeChoice(fields, key, choices) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw new LexError("ARG", key);
  }
  const token = fields[key].toUpperCase();
  if (!choices.includes(token)) {
    throw new LexError("ARG", token);
  }
  return token;
}

function decodeCount(tokens, expected) {
  if (tokens.length !== expected) {
    throw new LexError("SYNTAX", String(tokens.length));
  }
  return true;
}

module.exports = { LexError, splitLine, decodePairs, decodeInt, decodeTeam, decodeChoice, decodeCount };
