"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function lexLine(raw) {
  const line = raw.trim();
  if (line.length === 0) return null;
  const parts = line.split(/\s+/);
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseIntToken(token, low, high) {
  const body = token.startsWith("-") ? token.slice(1) : token;
  if (body.length === 0 || !/^[0-9]+$/.test(body)) throw new CommandError("BAD_ARG");
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CommandError("BAD_ARG");
  }
  return value;
}

function requireArity(args, expected) {
  if (args.length !== expected) throw new CommandError("SYNTAX");
}

function parseName(token, limit) {
  if (!/^[A-Za-z0-9_-]+$/.test(token) || token.length > limit) {
    throw new CommandError("BAD_ARG");
  }
  return token;
}

function parseStatus(token, allowAll = false) {
  const value = token.toUpperCase();
  const allowed = new Set(["OPEN", "ACTIVE", "DONE"]);
  if (allowAll) allowed.add("ALL");
  if (!allowed.has(value)) throw new CommandError("BAD_ARG");
  return value;
}

module.exports = {
  CommandError, lexLine, parseIntToken, requireArity, parseName, parseStatus,
};
