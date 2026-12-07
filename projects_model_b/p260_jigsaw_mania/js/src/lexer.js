"use strict";

// Token decoding and bounds validation for the Jigsaw Mania protocol.
const MAX_ID_LENGTH = 24;
const UINT_LIMIT = 1000000000;
const ID_PATTERN = new RegExp(`^[A-Za-z0-9_-]{1,${MAX_ID_LENGTH}}$`);
const UPDATE_KEYS = new Set(["placed", "moves", "elapsed", "hints"]);
const FILTER_KEYS = new Set(["difficulty", "status", "min_pieces", "max_pieces"]);
const STATUS_VALUES = new Set(["active", "complete"]);

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.name = "ProtocolError";
    this.code = code;
  }
}

function fail(code) {
  throw new ProtocolError(code);
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") fail("SYNTAX");
  const parts = trimmed.split(/\s+/);
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function decodeId(raw) {
  if (!ID_PATTERN.test(raw)) fail("ARG");
  return raw;
}

function decodeUint(raw, low = 0, high = UINT_LIMIT) {
  if (!/^\d+$/.test(raw)) fail("ARG");
  const value = Number(raw);
  if (value < low || value > high) fail("RANGE");
  return value;
}

function decodeKeyValues(tokens, allowed) {
  const values = Object.create(null);
  for (const token of tokens) {
    const equalsCount = token.split("=").length - 1;
    if (equalsCount !== 1) fail("SYNTAX");
    const [key, raw] = token.split("=");
    const lowerKey = key.toLowerCase();
    if (!allowed.has(lowerKey) || lowerKey in values || raw === "") fail("ARG");
    values[lowerKey] = raw;
  }
  if (tokens.length === 0) fail("ARG");
  return values;
}

function decodeFilters(tokens) {
  const raw = tokens.length > 0
    ? decodeKeyValues(tokens, FILTER_KEYS)
    : Object.create(null);
  const criteria = {};
  if ("difficulty" in raw) {
    criteria.difficulty = decodeUint(raw.difficulty, 1, 5);
  }
  if ("status" in raw) {
    const status = raw.status.toLowerCase();
    if (!STATUS_VALUES.has(status)) fail("ARG");
    criteria.status = status;
  }
  if ("min_pieces" in raw) {
    criteria.minPieces = decodeUint(raw.min_pieces, 4, 1000);
  }
  if ("max_pieces" in raw) {
    criteria.maxPieces = decodeUint(raw.max_pieces, 4, 1000);
  }
  const lowerBound = criteria.minPieces === undefined ? 0 : criteria.minPieces;
  const upperBound = criteria.maxPieces === undefined ? 1000 : criteria.maxPieces;
  if (lowerBound > upperBound) fail("RANGE");
  return criteria;
}

module.exports = {
  UPDATE_KEYS,
  ProtocolError,
  fail,
  tokenize,
  decodeId,
  decodeUint,
  decodeKeyValues,
  decodeFilters,
};
