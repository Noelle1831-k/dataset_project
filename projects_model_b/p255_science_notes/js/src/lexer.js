"use strict";

const COMMANDS = new Set(["CREATE", "NOTE", "UPDATE", "REMOVE", "ROLLBACK", "QUERY"]);
const STOP_WORDS = new Set(["EXIT", "QUIT", "EOF"]);
const INTEGER = /^[0-9]+$/;
const WORD = /^[A-Za-z][A-Za-z0-9_-]{0,23}$/;

function inputFault(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return { command: "", args: {} };
  const command = parts[0];
  if (STOP_WORDS.has(command)) {
    if (parts.length > 1) throw inputFault("BAD_ARG");
    return { command, args: {} };
  }
  if (!COMMANDS.has(command)) throw inputFault("SYNTAX");
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const item = parts[index];
    const equals = item.indexOf("=");
    if (equals < 1 || equals !== item.lastIndexOf("=") || equals === item.length - 1) {
      throw inputFault("SYNTAX");
    }
    const key = item.slice(0, equals);
    if (Object.prototype.hasOwnProperty.call(args, key)) throw inputFault("SYNTAX");
    args[key] = item.slice(equals + 1);
  }
  return { command, args };
}

function allowKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw inputFault("BAD_ARG");
  }
}

function requireArg(args, key) {
  if (args[key] === undefined) throw inputFault("BAD_ARG");
  return args[key];
}

function asInt(args, key, fallback, low, high) {
  const raw = args[key];
  if (raw === undefined) {
    if (fallback === null) throw inputFault("BAD_ARG");
    return fallback;
  }
  if (!INTEGER.test(raw)) throw inputFault("BAD_ARG");
  const value = Number(raw);
  if (value < low || value > high) throw inputFault("RANGE");
  return value;
}

function asEnum(args, key, allowed, fallback) {
  const raw = args[key] === undefined ? fallback : args[key];
  if (raw === undefined || !allowed.includes(raw)) throw inputFault("BAD_ARG");
  return raw;
}

function asToken(args, key, fallback) {
  const raw = args[key] === undefined ? fallback : args[key];
  if (raw === undefined || !WORD.test(raw)) throw inputFault("BAD_ARG");
  return raw;
}

module.exports = { tokenize, allowKeys, requireArg, asInt, asEnum, asToken, inputFault };
