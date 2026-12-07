"use strict";

const VERBS = new Set([
  "REGISTER", "MOVE", "ENGAGE", "UPGRADE", "FILTER", "SCORE", "ROLLBACK", "EXIT", "QUIT",
]);

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function requireKeys(params, keys) {
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) {
      throw new CommandError("SYNTAX");
    }
  }
}

function rejectExtra(params, allowed) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) {
      throw new CommandError("SYNTAX");
    }
  }
}

function parseUint(raw, low, high) {
  if (typeof raw !== "string" || !/^[0-9]+$/.test(raw)) {
    throw new CommandError("BAD_ARG");
  }
  if (raw.length > 9) {
    throw new CommandError("RANGE");
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) {
    throw new CommandError("RANGE");
  }
  return value;
}

function parseId(raw) {
  if (typeof raw !== "string" || raw.length < 1 || raw.length > 24) {
    throw new CommandError("BAD_ARG");
  }
  if (!/^[A-Za-z0-9_]+$/.test(raw)) {
    throw new CommandError("BAD_ARG");
  }
  return raw;
}

function tokenize(line) {
  if (line.length > 4096) {
    throw new CommandError("SYNTAX");
  }
  const parts = line.trim().split(/\s+/);
  const verb = parts[0].toUpperCase();
  const params = {};
  for (let i = 1; i < parts.length; i += 1) {
    const part = parts[i];
    const split = part.indexOf("=");
    if (split < 1 || split === part.length - 1) {
      throw new CommandError("SYNTAX");
    }
    const key = part.slice(0, split).toLowerCase();
    const raw = part.slice(split + 1);
    if (!key || !raw || Object.prototype.hasOwnProperty.call(params, key)) {
      throw new CommandError("SYNTAX");
    }
    params[key] = raw;
  }
  return { verb, params };
}

module.exports = {
  VERBS,
  CommandError,
  requireKeys,
  rejectExtra,
  parseUint,
  parseId,
  tokenize,
};
