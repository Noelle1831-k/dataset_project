"use strict";

// Token, key=value and bounds validation for the dungeon line protocol.

const MAX_TOKENS = 10;
const MAX_TOKEN_LEN = 32;
const MAX_ID_LEN = 12;
const ID_EXTRA = "_-";

const INT_BOUNDS = {
  maxhp: [10, 1000],
  focus: [1, 200],
  tier: [1, 5],
  reward: [10, 900],
  cost: [1, 25],
  n: [1, 1000],
  minreward: [0, 900],
  k: [0, 1000],
};

const WORD_VALUES = {
  state: ["LOCKED", "OPEN", "SOLVED"],
  sort: ["id", "reward", "tier"],
};

const SCHEMAS = {
  INIT: { required: [], optional: ["maxhp", "focus"] },
  ROOM: { required: ["id", "tier", "reward", "cost"], optional: [] },
  ENTER: { required: ["room"], optional: [] },
  HINT: { required: ["room"], optional: [] },
  SOLVE: { required: ["room"], optional: [] },
  ROLLBACK: { required: ["n"], optional: [] },
  FILTER: { required: [], optional: ["state", "tier", "minreward", "id", "sort", "k"] },
  STATS: { required: [], optional: [] },
  EXIT: { required: [], optional: [] },
  QUIT: { required: [], optional: [] },
};

function isAsciiAlpha(text) {
  if (!text) return false;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (!lower && !upper) return false;
  }
  return true;
}

function isLowerAlpha(text) {
  if (!text) return false;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "a" || ch > "z") return false;
  }
  return true;
}

function isDigitText(text) {
  if (!text || text.length > 9) return false;
  for (let i = 0; i < text.length; i += 1) {
    if (text[i] < "0" || text[i] > "9") return false;
  }
  return true;
}

function decodeInt(text) {
  if (!isDigitText(text)) return null;
  return Number(text);
}

function validId(text) {
  if (!text || text.length > MAX_ID_LEN) return false;
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (alpha || digit || ID_EXTRA.includes(ch)) continue;
    return false;
  }
  return true;
}

function syntax(detail) {
  return "ERR SYNTAX " + detail;
}

function parseLine(line) {
  const tokens = line.trim().split(/\s+/);
  if (tokens.length === 0 || tokens[0] === "") return null;
  if (tokens.length > MAX_TOKENS) return { error: syntax("too_many_tokens") };
  const head = tokens[0];
  if (head.length > MAX_TOKEN_LEN || !isAsciiAlpha(head)) {
    return { error: syntax("bad_token") };
  }
  const args = {};
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    const eq = token.indexOf("=");
    if (token.length > MAX_TOKEN_LEN || eq < 0 || token.indexOf("=", eq + 1) >= 0) {
      return { error: syntax("bad_token") };
    }
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (!key || !value || !isLowerAlpha(key)) {
      return { error: syntax("bad_token") };
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { error: syntax("dup_key=" + key) };
    }
    args[key] = value;
  }
  return { cmd: head.toUpperCase(), args };
}

function validateArgs(cmd, args) {
  const schema = SCHEMAS[cmd];
  if (!schema) return syntax("unknown_cmd=" + cmd);
  const allowed = schema.required.concat(schema.optional);
  for (const key of Object.keys(args)) {
    if (allowed.includes(key)) continue;
    if (INT_BOUNDS[key] || WORD_VALUES[key] || key === "id" || key === "room") {
      return syntax("extra_arg");
    }
    return syntax("unknown_key=" + key);
  }
  for (const key of schema.required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return syntax("missing_key=" + key);
    }
  }
  for (const [key, value] of Object.entries(args)) {
    if (key === "id" || key === "room") {
      if (!validId(value)) return "ERR ARG " + key;
    } else if (WORD_VALUES[key]) {
      if (!WORD_VALUES[key].includes(value)) return "ERR ARG " + key;
    } else {
      const bounds = INT_BOUNDS[key];
      const number = decodeInt(value);
      if (number === null || number < bounds[0] || number > bounds[1]) {
        return "ERR ARG " + key;
      }
    }
  }
  return null;
}

function argInt(args, key, fallback) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) return fallback;
  return decodeInt(args[key]);
}

module.exports = { parseLine, validateArgs, argInt, decodeInt, validId };
