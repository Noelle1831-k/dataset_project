"use strict";

const MAX_PARAMS = 8;
const INT_LIMIT = 2147483647;
const WORD_RE = /^[A-Za-z]+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitCommand(line) {
  const parts = line.trim().split(/\s+/);
  if (!parts.length || parts[0] === "") {
    throw new ProtocolError("SYNTAX");
  }
  if (!WORD_RE.test(parts[0])) {
    throw new ProtocolError("SYNTAX");
  }
  return { cmd: parts[0].toUpperCase(), tokens: parts.slice(1) };
}

function tokenize(line) {
  const { cmd, tokens } = splitCommand(line);
  if (tokens.length > MAX_PARAMS) {
    throw new ProtocolError("ARGS");
  }
  const params = {};
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      throw new ProtocolError("SYNTAX");
    }
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (!key || !value) {
      throw new ProtocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(params, key)) {
      throw new ProtocolError("ARGS");
    }
    params[key] = value;
  }
  return { cmd, params };
}

function rejectUnknown(params, allowed) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) {
      throw new ProtocolError("ARGS");
    }
  }
}

function intToken(text) {
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (!body) {
    return false;
  }
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function decodeInt(text) {
  if (!intToken(text)) {
    throw new ProtocolError("VALUE");
  }
  return Number(text);
}

function intParam(params, key, allowed, fallback) {
  rejectUnknown(params, allowed);
  if (params[key] === undefined) {
    if (fallback === undefined) {
      throw new ProtocolError("ARGS");
    }
    return fallback;
  }
  return decodeInt(params[key]);
}

module.exports = {
  ProtocolError,
  tokenize,
  rejectUnknown,
  intToken,
  decodeInt,
  intParam,
  MAX_PARAMS,
  INT_LIMIT,
};
