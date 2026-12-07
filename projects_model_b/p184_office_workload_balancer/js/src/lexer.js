"use strict";

/** Stable command error carrying the code rendered by main. */
function makeError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

/** Tokenize a non-blank protocol line into a command and argument object. */
function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") return null;
  const command = parts[0].toUpperCase();
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const equals = part.indexOf("=");
    if (equals <= 0 || equals === part.length - 1) throw makeError("SYNTAX");
    const key = part.slice(0, equals).toLowerCase();
    const value = part.slice(equals + 1);
    if (!key || Object.prototype.hasOwnProperty.call(args, key)) throw makeError("SYNTAX");
    args[key] = value;
  }
  return { command, args };
}

/** Decode strict ASCII integers without accepting parseInt prefixes. */
function asInt(raw, low, high) {
  if (typeof raw !== "string" || !/^[+-]?[0-9]+$/.test(raw)) throw makeError("ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) throw makeError("ARG");
  if (low !== undefined && value < low) throw makeError("RANGE");
  if (high !== undefined && value > high) throw makeError("RANGE");
  return value;
}

/** Validate a compact case-sensitive entity identifier. */
function asId(raw) {
  if (typeof raw !== "string" || raw.length < 1 || raw.length > 31) throw makeError("ARG");
  if (!/^[A-Za-z0-9_-]+$/.test(raw) || raw.startsWith("-")) throw makeError("ARG");
  return raw;
}

/** Validate a whitespace-free display name. */
function asName(raw) {
  if (typeof raw !== "string" || raw.length < 1 || raw.length > 40) throw makeError("ARG");
  if (/\s/.test(raw)) throw makeError("ARG");
  return raw;
}

/** Decode only OPEN and DONE task states. */
function asStatus(raw) {
  const status = raw.toUpperCase();
  if (status !== "OPEN" && status !== "DONE") throw makeError("ARG");
  return status;
}

/** Require every named key and return its raw value in order. */
function requireArgs(args, keys) {
  return keys.map((key) => {
    if (!Object.prototype.hasOwnProperty.call(args, key)) throw makeError("SYNTAX");
    return args[key];
  });
}

/** Reject any key outside the command's explicit allow-list. */
function rejectExtra(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw makeError("SYNTAX");
  }
}

module.exports = { makeError, tokenize, asInt, asId, asName, asStatus, requireArgs, rejectExtra };
