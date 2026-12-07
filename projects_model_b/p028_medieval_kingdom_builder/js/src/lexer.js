"use strict";

const MAX_ARG_VALUE = 1000000000;
const MAX_DIGITS = 9;

class TokenError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitTokens(line) {
  return line
    .trim()
    .split(/\s+/)
    .filter((token) => token.length > 0);
}

function decodeInt(raw) {
  const text = String(raw).trim();
  if (!text) {
    throw new TokenError("EMPTY_NUMBER");
  }
  const body = text[0] === "-" ? text.slice(1) : text;
  if (!body || body.length > MAX_DIGITS) {
    throw new TokenError("NUMBER_LENGTH");
  }
  if (!/^[0-9]+$/.test(body)) {
    throw new TokenError("NUMBER_DIGITS");
  }
  const value = Number(text);
  if (!Number.isFinite(value) || value < -MAX_ARG_VALUE || value > MAX_ARG_VALUE) {
    throw new TokenError("NUMBER_RANGE");
  }
  return Math.trunc(value);
}

function decodePairs(tokens) {
  const pairs = {};
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    if (!token.includes("=")) {
      throw new TokenError("MISSING_EQUALS");
    }
    const cut = token.indexOf("=");
    const key = token.slice(0, cut);
    if (!key || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new TokenError("BAD_KEY");
    }
    if (!/^[a-z]+$/.test(key)) {
      throw new TokenError("BAD_KEY");
    }
    pairs[key] = token.slice(cut + 1);
  }
  return pairs;
}

function parseCommand(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return { verb: null, pairs: {}, error: "EMPTY" };
  }
  const verb = tokens[0];
  let pairs;
  try {
    pairs = decodePairs(tokens.slice(1));
  } catch (err) {
    return { verb, pairs: {}, error: "SYNTAX" };
  }
  if (!/^[A-Z]+$/.test(verb)) {
    return { verb: null, pairs: {}, error: "SYNTAX" };
  }
  return { verb, pairs, error: null };
}

function intArg(pairs, key, fallback, required) {
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    if (required === false) {
      return [fallback, null];
    }
    return [null, "BAD_ARG"];
  }
  try {
    return [decodeInt(pairs[key]), null];
  } catch (err) {
    return [null, "BAD_VALUE"];
  }
}

function wordArg(pairs, key, maxLen) {
  const limit = maxLen === undefined ? 16 : maxLen;
  if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
    return [null, "BAD_ARG"];
  }
  const raw = pairs[key];
  if (!raw || raw.length > limit || !/^[a-z]+$/.test(raw)) {
    return [null, "BAD_VALUE"];
  }
  return [raw, null];
}

module.exports = {
  TokenError,
  splitTokens,
  decodeInt,
  decodePairs,
  parseCommand,
  intArg,
  wordArg,
};
