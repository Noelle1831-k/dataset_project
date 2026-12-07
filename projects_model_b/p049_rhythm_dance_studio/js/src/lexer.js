'use strict';
// Line tokenizer: splitting, typed integer decoding and identifier checks.
const STYLES = ["JAZZ", "HIPHOP", "BALLET", "SALSA", "TAP"];
const FIELDS = ["LEVEL", "FEE", "ENROLLED", "RATING"];
const ARITY = { REGISTER: 4, UPDATE: 3, REMOVE: 1, ROLLBACK: 1,
  FILTER: 3, LEADERBOARD: 1, REPORT: 0, EXIT: 0, QUIT: 0 };

function splitLine(raw) {
  const parts = raw.trim().split(/\s+/);
  return parts.filter((tok) => tok.length > 0);
}

function isDigits(token) {
  if (!token) {
    return false;
  }
  for (const ch of token) {
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseInteger(token, low, high) {
  if (!isDigits(token)) {
    return { ok: false, code: "ARG_TYPE", value: 0 };
  }
  const value = Number(token);
  if (value < low || value > high) {
    return { ok: false, code: "ARG_RANGE", value: 0 };
  }
  return { ok: true, code: "", value: value };
}

function validId(token) {
  if (token.length < 1 || token.length > 16) {
    return false;
  }
  for (const ch of token) {
    const digit = ch >= "0" && ch <= "9";
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    if (!(digit || upper || lower || ch === "_")) {
      return false;
    }
  }
  return true;
}

function decode(tokens) {
  const cmd = tokens[0].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(ARITY, cmd)) {
    return { ok: false, code: "UNKNOWN_CMD", cmd: cmd, args: [] };
  }
  const args = tokens.slice(1);
  if (args.length !== ARITY[cmd]) {
    return { ok: false, code: "SYNTAX", cmd: cmd, args: [] };
  }
  return { ok: true, code: "", cmd: cmd, args: args };
}

module.exports = { STYLES, FIELDS, ARITY, splitLine, isDigits, parseInteger, validId, decode };
