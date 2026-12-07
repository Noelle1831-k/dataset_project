"use strict";

// Strict line tokenization and scalar decoding for the framing protocol.
const ID_MAX = 32;
const STYLES = ["classic", "modern", "artistic"];
const EFFECTS = ["none", "shadow", "vignette"];
const UPDATE_FIELDS = ["style", "width", "border", "effect"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function decodeInt(token, low, high) {
  if (typeof token !== "string" || token.length === 0 || token[0] === "+") {
    throw new LexError("ARG");
  }
  if (!/^-?\d+$/.test(token)) throw new LexError("ARG");
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new LexError("ARG");
  }
  return value;
}

function decodeId(token) {
  if (typeof token !== "string" || token.length < 1 || token.length > ID_MAX) {
    throw new LexError("ARG");
  }
  for (const ch of token) {
    const code = ch.charCodeAt(0);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!(alpha || digit || ch === "_" || ch === "-")) throw new LexError("ARG");
  }
  return token;
}

function decodeChoice(token, choices) {
  const lowered = token.toLowerCase();
  if (!choices.includes(lowered)) throw new LexError("ARG");
  return lowered;
}

function splitPairs(tokens) {
  const pairs = [];
  const seen = new Set();
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) throw new LexError("SYNTAX");
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!UPDATE_FIELDS.includes(key) || value.length === 0 || seen.has(key)) {
      throw new LexError("SYNTAX");
    }
    seen.add(key);
    pairs.push({ key, value });
  }
  if (pairs.length === 0) throw new LexError("SYNTAX");
  return pairs;
}

function decodeFilterClauses(tokens) {
  const clauses = {};
  const ranges = {
    min_width: [0, 2000], max_width: [0, 2000], min_score: [0, 100000],
    max_score: [0, 100000], limit: [1, 1000],
  };
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 0) throw new LexError("SYNTAX");
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (value.length === 0 || Object.prototype.hasOwnProperty.call(clauses, key)) {
      throw new LexError("SYNTAX");
    }
    if (key === "style") clauses[key] = decodeChoice(value, STYLES);
    else if (key === "effect") clauses[key] = decodeChoice(value, EFFECTS);
    else if (key === "sort") clauses[key] = decodeChoice(value, ["score", "width", "border", "id"]);
    else if (Object.prototype.hasOwnProperty.call(ranges, key)) {
      const span = ranges[key];
      clauses[key] = decodeInt(value, span[0], span[1]);
    } else throw new LexError("ARG");
  }
  return clauses;
}

module.exports = { LexError, STYLES, EFFECTS, decodeInt, decodeId,
  decodeChoice, splitPairs, decodeFilterClauses, tokenize };
