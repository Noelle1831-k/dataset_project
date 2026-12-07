"use strict";

const COMMANDS = [
  "DEPLOY", "TICK", "RESTOCK", "ENGAGE", "ROLLBACK", "FILTER", "REPORT", "INSPECT",
  "EXIT", "QUIT",
];

const SCHEMA = {
  DEPLOY: { required: ["runner", "class", "pace", "health"], optional: [] },
  TICK: { required: ["n"], optional: [] },
  RESTOCK: { required: ["runner", "units"], optional: [] },
  ENGAGE: { required: ["runner", "zombies"], optional: [] },
  ROLLBACK: { required: ["steps"], optional: [] },
  FILTER: { required: [], optional: ["class", "status", "min_dist", "min_score", "top"] },
  REPORT: { required: [], optional: ["top"] },
  INSPECT: { required: ["runner"], optional: [] },
};

const CLASSES = ["TRACEUR", "GUNNER", "MEDIC", "SCAV"];
const STATUSES = ["ACTIVE", "DOWNED", "EXTRACTED"];
const INT_BOUNDS = {
  pace: [1, 10], health: [1, 100], n: [1, 200], units: [1, 100],
  zombies: [1, 40], steps: [1, 32], min_dist: [0, 100000],
  min_score: [0, 1000000], top: [1, 10],
};

function isIdentifier(text) {
  return /^[a-z][a-z0-9_-]{0,15}$/.test(text);
}

function splitPairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0] === "" || parts[1] === "") {
      return { ok: false, code: "SYNTAX" };
    }
    const key = parts[0];
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { ok: false, code: "SYNTAX" };
    }
    pairs[key] = parts[1];
  }
  return { ok: true, pairs };
}

function decodeInt(raw, lo, hi) {
  if (!/^[0-9]{1,9}$/.test(raw)) {
    return null;
  }
  const value = Number(raw);
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function decodeValues(pairs) {
  const args = {};
  for (const key of Object.keys(pairs)) {
    const raw = pairs[key];
    if (key === "runner") {
      if (!isIdentifier(raw)) {
        return { ok: false, code: "BAD_ARG" };
      }
      args[key] = raw;
    } else if (key === "class") {
      if (!CLASSES.includes(raw)) {
        return { ok: false, code: "BAD_ARG" };
      }
      args[key] = raw;
    } else if (key === "status") {
      if (!STATUSES.includes(raw)) {
        return { ok: false, code: "BAD_ARG" };
      }
      args[key] = raw;
    } else {
      const bounds = INT_BOUNDS[key];
      if (bounds === undefined) {
        return { ok: false, code: "UNKNOWN_KEY" };
      }
      const value = decodeInt(raw, bounds[0], bounds[1]);
      if (value === null) {
        return { ok: false, code: "BAD_ARG" };
      }
      args[key] = value;
    }
  }
  return { ok: true, args };
}

function decodeCommand(line) {
  const tokens = line.trim().split(/\s+/);
  if (tokens.length === 1 && tokens[0] === "") {
    return { command: null, args: null, error: "SYNTAX" };
  }
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) {
      return { command: null, args: null, error: "SYNTAX" };
    }
    return { command, args: {}, error: null };
  }
  const schema = SCHEMA[command];
  if (schema === undefined) {
    return { command: null, args: null, error: "UNKNOWN_COMMAND" };
  }
  const split = splitPairs(tokens.slice(1));
  if (!split.ok) {
    return { command: null, args: null, error: split.code };
  }
  const allowed = schema.required.concat(schema.optional);
  for (const key of Object.keys(split.pairs)) {
    if (!allowed.includes(key)) {
      return { command: null, args: null, error: "UNKNOWN_KEY" };
    }
  }
  for (const key of schema.required) {
    if (!Object.prototype.hasOwnProperty.call(split.pairs, key)) {
      return { command: null, args: null, error: "MISSING_ARG" };
    }
  }
  const decoded = decodeValues(split.pairs);
  if (!decoded.ok) {
    return { command: null, args: null, error: decoded.code };
  }
  return { command, args: decoded.args, error: null };
}

module.exports = { COMMANDS, SCHEMA, CLASSES, STATUSES, INT_BOUNDS, decodeCommand, isIdentifier };
