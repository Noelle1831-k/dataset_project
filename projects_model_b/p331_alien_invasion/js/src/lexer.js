"use strict";
// Strict token decoding shared by every command handler.

function tokenize(line) {
  const text = line.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const cmd = parts[0].toUpperCase();
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    if ((token.match(/=/g) || []).length !== 1) return { error: "ERR SYNTAX_ARGS" };
    const cut = token.indexOf("=");
    const key = token.slice(0, cut).toLowerCase();
    const value = token.slice(cut + 1);
    if (!key || !value) return { error: "ERR SYNTAX_ARGS" };
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { error: `ERR DUP_KEY key=${key}` };
    }
    args[key] = value;
  }
  return { cmd, args };
}

function checkKeys(command, allowed) {
  for (const key of Object.keys(command.args)) {
    if (!allowed.includes(key)) return `ERR UNKNOWN_KEY key=${key}`;
  }
  return null;
}

function parseIntStrict(raw, key, low, high) {
  let sign = 1;
  let body = raw;
  if (body.startsWith("-")) { sign = -1; body = body.slice(1); }
  else if (body.startsWith("+")) body = body.slice(1);
  if (!/^[0-9]+$/.test(body)) return { error: `ERR BAD_ARG key=${key}` };
  const value = sign * parseInt(body, 10);
  if (value < low || value > high) return { error: `ERR BAD_ARG key=${key}` };
  return { value };
}

function requireArg(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key)
    ? { value: args[key] } : { error: `ERR MISSING_ARG key=${key}` };
}

module.exports = { tokenize, checkKeys, parseIntStrict, requireArg };
