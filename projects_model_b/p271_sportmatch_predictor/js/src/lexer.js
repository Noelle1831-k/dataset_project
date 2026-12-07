"use strict";

/** Line tokenizer and typed decoders; returns plain data, never throws. */

const MAX_DIGITS = 9;
const MAX_ID_LEN = 32;
const MAX_TEAM_LEN = 24;
const SPORTS = ["SOCCER", "BASKETBALL", "TENNIS", "HOCKEY", "BASEBALL"];
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;
const TEAM_PATTERN = /^[A-Za-z0-9_.-]+$/;

function tokenize(line) {
  /** Split one raw input line into {verb, args}, or null for blanks. */
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseInteger(token) {
  /** Decode an optional-sign decimal token, or null when malformed. */
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const signed = token[0] === "+" || token[0] === "-";
  const body = signed ? token.slice(1) : token;
  if (body.length === 0 || body.length > MAX_DIGITS) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = parseInt(body, 10);
  return signed && token[0] === "-" ? -value : value;
}

function boundedInteger(token, low, high) {
  /** Decode a bounded integer into {ok, value, code}. */
  const value = parseInteger(token);
  if (value === null) {
    return { ok: false, value: 0, code: "SYNTAX" };
  }
  if (value < low || value > high) {
    return { ok: false, value: 0, code: "BAD_NUMBER" };
  }
  return { ok: true, value, code: null };
}

function validId(token) {
  /** Match ids are bounded alphanumerics with dash/underscore separators. */
  return typeof token === "string" && token.length <= MAX_ID_LEN && ID_PATTERN.test(token);
}

function validTeam(token) {
  /** Team labels additionally allow a dot separator. */
  return typeof token === "string" && token.length <= MAX_TEAM_LEN && TEAM_PATTERN.test(token);
}

function decodeSport(token) {
  /** Normalize a sport token into {sport, code}. */
  if (typeof token !== "string" || token.length === 0) {
    return { sport: null, code: "UNKNOWN_SPORT" };
  }
  const sport = token.toUpperCase();
  if (SPORTS.indexOf(sport) < 0) {
    return { sport: null, code: "UNKNOWN_SPORT" };
  }
  return { sport, code: null };
}

function arityOk(args, expected) {
  /** Exact positional arity check shared by every handler. */
  return args.length === expected;
}

module.exports = {
  SPORTS,
  arityOk,
  boundedInteger,
  decodeSport,
  parseInteger,
  tokenize,
  validId,
  validTeam,
};
